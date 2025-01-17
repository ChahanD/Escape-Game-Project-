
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
NMS_THRESHOLD = 0.4      # seuil pour non-maximum suppression (NMS)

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

found_objects = set()  # objets trouvés dans les bonnes zones
task_completed = False  # indicateur de tâche terminée

# chrono
start_time = time.time()
max_time = 120
time_expired = False  # indicateur de fin de temps

# fonction chrono
def display_timer(start_time, max_time):
    elapsed_time = time.time() - start_time
    remaining_time = max(0, max_time - elapsed_time)
    minutes = int(remaining_time // 60)
    seconds = int(remaining_time % 60)
    return f"time left: {minutes:02}:{seconds:02}"

# fonction pour vérifier si un objet est dans une zone
def is_in_zone(x, y, w, h, zone):
    x_min, y_min, x_max, y_max = zones[zone]
    center_x = x + w // 2
    center_y = y + h // 2
    return x_min <= center_x <= x_max and y_min <= center_y <= y_max

# configuration mqtt
broker_address = "192.168.1.227"
broker_port = 1883
username = "escape"
password = "game"
topic = "escape_game/challenges"

# création du client mqtt
client = mqtt.Client()
client.username_pw_set(username, password)
client.connect(broker_address, broker_port, 60)

# tant que la caméra est ouverte, on capture les images
while True:
    ret, frame = camera.read()
    if not ret:
        print("erreur : impossible de capturer la vidéo.")
        break

    # vérifier si la tâche est terminée ou si le temps est écoulé
    if not task_completed and time.time() - start_time > max_time:
        time_expired = True
        client.publish(topic, "fail")  # publier échec

    if not task_completed and not time_expired:
        # prétraitement de l'image pour yolo
        height, width = frame.shape[:2]
        # création d'un blob d'image pour yolo
        blob = cv2.dnn.blobFromImage(frame, 1 / 255.0, (608, 608), swapRB=True, crop=False)
        net.setInput(blob)  # entrée du réseau yolo
        layer_names = net.getUnconnectedOutLayersNames()
        outputs = net.forward(layer_names)

        # analyse des sorties
        class_ids = []
        confidences = []
        boxes = []
        zone_objects = set()  # objets trouvés dans les bonnes zones

        # parcourir les détections et filtrer les objets (source: prof)
        for output in outputs:
            for detection in output:
                scores = detection[5:]
                class_id = np.argmax(scores)
                confidence = scores[class_id]

                if confidence > CONFIDENCE_THRESHOLD:
                    # coordonnées de la bounding box
                    center_x = int(detection[0] * width)
                    center_y = int(detection[1] * height)
                    w = int(detection[2] * width)
                    h = int(detection[3] * height)
                    x = int(center_x - w / 2)
                    y = int(center_y - h / 2)

                    class_ids.append(class_id)
                    confidences.append(float(confidence))
                    boxes.append([x, y, w, h])

        # supp des doublons
        indices = cv2.dnn.NMSBoxes(boxes, confidences, CONFIDENCE_THRESHOLD, NMS_THRESHOLD)

        # dessiner les bounding boxes et vérifier les zones
        if len(indices) > 0:
            for i in indices.flatten():
                x, y, w, h = boxes[i]
                label = str(classes[class_ids[i]])
                confidence = confidences[i]

                # couleur pour les objets cibles et non-cibles
                color = (0, 255, 0) if label in objects_to_find else (255, 0, 0)  # vert si cible, rouge sinon
                cv2.rectangle(frame, (x, y), (x + w, y + h), color, 2)
                cv2.putText(frame, f"{label}: {confidence:.2f}",
                            (x, y - 10), cv2.FONT_HERSHEY_SIMPLEX, 0.5, color, 2)

                # vérif si l'objet est dans sa zone définie
                if label in objects_to_find and is_in_zone(x, y, w, h, objects_to_find[label]):
                    zone_objects.add(label)

        # vérif si tous les objets sont dans leurs zones
        if zone_objects == set(objects_to_find.keys()):
            task_completed = True
            print("félicitations ! tous les objets sont dans leurs zones respectives.")
            client.publish(topic, "challenge_9")  # publier réussite

    # affichage texte approprié
    if task_completed:
        cv2.putText(frame, "felicitation! passez a l'epreuve suivante.", (50, 50),
                    cv2.FONT_HERSHEY_SIMPLEX, 1, (0, 255, 0), 2)
    elif time_expired:
        cv2.putText(frame, "game over", (width // 2 - 100, height // 2),
                    cv2.FONT_HERSHEY_SIMPLEX, 1, (0, 0, 255), 2)
    else:
        # affichage chronomètre
        cv2.putText(frame, display_timer(start_time, max_time), (10, height - 10),
                    cv2.FONT_HERSHEY_SIMPLEX, 1, (255, 255, 255), 2)

    # affichage vidéo
    cv2.imshow("object detection", frame)

    # quitter avec 'q'
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

# libération des ressources
camera.release()
cv2.destroyAllWindows()