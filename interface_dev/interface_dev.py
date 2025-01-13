import tkinter as tk
from tkinter import ttk
import time
from PIL import Image, ImageTk  # Pour charger des images PNG
import paho.mqtt.client as mqtt
import threading

# Configuration des épreuves
challenges = {
    # Jeu de LEDS
    "challenge_1": {"image_before": None, "image_resolved": None, "status": False},

    # Débrancher les câbles colorés
    "challenge_2": {"image_before": None, "image_resolved": None, "status": False},

    # Capteur de poids
    "challenge_3": {"image_before": None, "image_resolved": None, "status": False},

    # Drone
    "challenge_4": {"image_before": None, "image_resolved": None, "status": False},

    # Labyrinth
    "challenge_5": {"image_before": None, "image_resolved": None, "status": False},

    # Hélice
    "challenge_6": {"image_before": None, "image_resolved": None, "status": False},

    # Rapport cyclique
    "challenge_7": {"image_before": None, "image_resolved": None, "status": False},

    # Ecrans symboles
    "challenge_8": {"image_before": None, "image_resolved": None, "status": False},

    # Vision par ordinateur
    "challenge_9": {"image_before": None, "image_resolved": None, "status": False},

    # Coffre avec cervo
    "challenge_10": {"image_before": None, "image_resolved": None, "status": False},
}

# Temps restant global
remaining_time = 3600  # 1 heure en secondes
timer_running = False # Variable pour contrôler l'état du timer
start_pressed = False  # Variable pour détecter le démarrage

# Fonction pour changer l'état d'une épreuve
def update_challenge(challenge_id):
    if challenge_id in challenges and timer_running:
        challenges[challenge_id]["status"] = True
        challenge_labels[challenge_id].config(image=challenges[challenge_id]["image_resolved"], bg="white")

# Fonction pour enlever 5 minutes au timer et afficher la pénalité
def subtract_time(minutes=5):
    global remaining_time, timer_running
    if timer_running:
        penalty_time = minutes * 60  # Convertir les minutes en secondes
        remaining_time = max(0, remaining_time - penalty_time)  # Empêcher d'aller en dessous de 0
        
        # Afficher "-5 minutes" en rouge
        penalty_win_label.config(text=f"-{minutes} minutes", fg="red")
        
        # Laisser le texte affiché pendant 2 secondes avant de le retirer
        root.after(2000, lambda: penalty_win_label.config(text=""))

# Fonction pour démarrer le timer
def start_timer():
    global timer_running, start_pressed
    timer_running = True
    start_pressed = True
    publish_message("start")

# Fonction pour arrêter le timer
def stop_timer():
    global timer_running
    timer_running = False

    start_button.destroy()  # Supprimer le bouton "Start"

    # Afficher "Bravo !" en vert
    penalty_win_label.config(text=f"Bravo !", fg="green")

# MQTT callback pour recevoir des messages
def on_message(client, userdata, msg):
    message = msg.payload.decode()
    if message == "fail":
        subtract_time(5)
    elif message.startswith("challenge_"):
        update_challenge(message)
        if message == "challenge_10":  # Arrêter le timer si c'est l'épreuve 10
            stop_timer()

# Configuration MQTT
mqtt_client = mqtt.Client()
mqtt_client.on_message = on_message

def start_mqtt():
    mqtt_client.connect("192.168.1.120", 1883, 60)  # Remplacez par votre serveur MQTT #134.214.51.245
    mqtt_client.subscribe("escape_game/challenges")  # Remplacez par votre topic
    mqtt_client.loop_forever()

def publish_message(message):
    mqtt_client.publish("escape_game/challenges", message)

# Compte à rebours
def countdown():
    global remaining_time, timer_running, start_pressed
    while not start_pressed:  # Attendre que le bouton "Start" soit cliqué
        time.sleep(0.1)
        root.update()
    while remaining_time >= 0 and timer_running:
        minutes, seconds = divmod(remaining_time, 60)
        timer_label.config(text=f"{minutes:02}:{seconds:02}")
        root.update()
        time.sleep(1)
        remaining_time -= 1

# Interface Tkinter
root = tk.Tk()
root.title("Escape Game Dev Interface")
root.geometry("2000x1000")


# Compte à rebours central
timer_label = tk.Label(root, text="60:00", font=("Helvetica", 200), fg="black")
timer_label.pack(pady=100)

# Ajoutez un label pour afficher la pénalité de temps sous le compte à rebours
penalty_win_label = tk.Label(root, text="", font=("Helvetica", 50))
penalty_win_label.pack(pady=10)

# Bouton Start
start_button = tk.Button(root, text="Start", font=("Helvetica", 30), command=start_timer)
start_button.pack(pady=20)

# Cadre pour les icônes des épreuves
challenges_frame = tk.Frame(root)
challenges_frame.pack(pady=50)

# Charger les images et créer les icônes des épreuves
challenge_labels = {}
for i, challenge_id in enumerate(challenges):
    # Charger les images (remplacez les chemins par vos fichiers PNG)
    image_before = Image.open(f"Images/Unresolved/{challenge_id}_before.png").resize((150, 150))
    image_resolved = Image.open(f"Images/Resolved/{challenge_id}_resolved.png").resize((150, 150))

    # Convertir en format compatible Tkinter
    challenges[challenge_id]["image_before"] = ImageTk.PhotoImage(image_before)
    challenges[challenge_id]["image_resolved"] = ImageTk.PhotoImage(image_resolved)

    # Créer un label pour afficher les images
    label = tk.Label(challenges_frame, image=challenges[challenge_id]["image_before"], bg="white", borderwidth=0)
    label.grid(row=0, column=i, padx=10, pady=10)
    challenge_labels[challenge_id] = label

# Démarrage des threads pour MQTT et le compte à rebours
mqtt_thread = threading.Thread(target=start_mqtt, daemon=True)
mqtt_thread.start()

countdown_thread = threading.Thread(target=countdown, daemon=True)
countdown_thread.start()

# Lancement de l'interface
root.mainloop()
