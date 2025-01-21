import time
import cv2
import numpy as np
import paho.mqtt.client as mqtt

# fichiers YOLO (je suis parti du code du prof dans le module de vision TP classification)
MODEL_CFG = "file/yolov3.cfg"
MODEL_WEIGHTS = "file/yolov3.weights"
COCO_NAMES = "file/coco.names"

# chargement des noms d'objets (COCO)
with open(COCO_NAMES, "r") as f:
    classes = f.read().strip().split("\n")

# chargement modèle YOLO
net = cv2.dnn.readNet(MODEL_WEIGHTS, MODEL_CFG)

# init capture webcam
camera = cv2.VideoCapture(2)  # l'indice indique la caméra à utiliser
camera.set(cv2.CAP_PROP_FRAME_WIDTH, 800)
camera.set(cv2.CAP_PROP_FRAME_HEIGHT, 600)
camera.set(cv2.CAP_PROP_BRIGHTNESS, 0)  # valeur entre 0 et 255

# param de détection
CONFIDENCE_THRESHOLD = 0.4  # seuil confiance pour la détection
NMS_THRESHOLD = 0.4  # seuil pour non-maximum suppression (NMS)

# objet à trouver sur l'écran et leur zone
objects_to_find = {
    "bear": "left",
    "zebra": "middle",
    "giraffe": "right"
}

# zones de détection pour chaque objet
zones = {
    "left": (0, 0, 400, 600),  # gauche
    "middle": (200, 0, 600, 600),  # milieu
    "right": (400, 0, 800, 600),  # droite
}

# mqtt configuration
broker_address = "192.168.1.227"
broker_port = 1883
username = "escape"
password = "game"
topic = "escape_game/challenges"

# création du client mqtt
client = mqtt.Client()
client.username_pw_set(username, password)
client.connect(broker_address, broker_port, 60)


def display_timer(start_time, max_time):
    elapsed_time = time.time() - start_time
    remaining_time = max(0, max_time - elapsed_time)
    minutes = int(remaining_time // 60)
    seconds = int(remaining_time % 60)
    return f"time left: {minutes:02}:{seconds:02}"


def is_in_zone(x, y, w, h, zone):
    x_min, y_min, x_max, y_max = zones[zone]
    center_x = x + w // 2
    center_y = y + h // 2
    return x_min <= center_x <= x_max and y_min <= center_y <= y_max

def on_publish(client, userdata, mid):
    print(f"Message publié avec ID {mid}")

client.on_publish = on_publish

# boucle principale
max_time = 120  # temps épreuve

while True:
    client.loop_start()
    task_completed = False
    start_time = time.time()
    time_expired = False

    while True:
        ret, frame = camera.read()
        if not ret:
            print("Erreur : Impossible de capturer la vidéo.")
            break

        # vérifier si la tâche est terminée ou si le temps est écoulé
        elapsed_time = time.time() - start_time
        if elapsed_time > max_time and not time_expired:
            # marquer comme expiré et publier le malus
            time_expired = True
            print("Temps expiré ! Publier malus...")
            client.publish(topic, "fail_2:0", qos=1)

        if time_expired:
            # Si le temps est expiré, relancer un nouveau cycle
            break

        # logiques de détection
        height, width = frame.shape[:2]
        blob = cv2.dnn.blobFromImage(frame, 1 / 255.0, (608, 608), swapRB=True, crop=False)
        net.setInput(blob)
        layer_names = net.getUnconnectedOutLayersNames()
        outputs = net.forward(layer_names)

        class_ids, confidences, boxes = [], [], []
        zone_objects = set()

        for output in outputs:
            for detection in output:
                scores = detection[5:]
                class_id = np.argmax(scores)
                confidence = scores[class_id]

                if confidence > CONFIDENCE_THRESHOLD:
                    center_x = int(detection[0] * width)
                    center_y = int(detection[1] * height)
                    w = int(detection[2] * width)
                    h = int(detection[3] * height)
                    x = int(center_x - w / 2)
                    y = int(center_y - h / 2)

                    class_ids.append(class_id)
                    confidences.append(float(confidence))
                    boxes.append([x, y, w, h])

        indices = cv2.dnn.NMSBoxes(boxes, confidences, CONFIDENCE_THRESHOLD, NMS_THRESHOLD)

        if len(indices) > 0:
            for i in indices.flatten():
                x, y, w, h = boxes[i]
                label = str(classes[class_ids[i]])
                confidence = confidences[i]
                color = (0, 255, 0) if label in objects_to_find else (255, 0, 0)
                cv2.rectangle(frame, (x, y), (x + w, y + h), color, 2)
                cv2.putText(frame, f"{label}: {confidence:.2f}", (x, y - 10),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.5, color, 2)

                if label in objects_to_find and is_in_zone(x, y, w, h, objects_to_find[label]):
                    zone_objects.add(label)

        if zone_objects == set(objects_to_find.keys()):
            task_completed = True
            client.publish(topic, "challenge_8")  # succès publié
            print("Félicitations ! Tous les objets sont dans leurs zones respectives.")
            break

        # affichage vidéo et chronomètre
        timer_display = display_timer(start_time, max_time)
        cv2.putText(frame, timer_display, (10, height - 10), cv2.FONT_HERSHEY_SIMPLEX, 1, (255, 255, 255), 2)
        cv2.imshow("object detection", frame)

        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    if task_completed:
        print("Tâche terminée avec succès.")
        break

camera.release()
cv2.destroyAllWindows()
