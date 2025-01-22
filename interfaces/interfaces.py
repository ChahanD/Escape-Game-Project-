import tkinter as tk
import re
import time
from PIL import Image, ImageTk  # Pour charger des images PNG
import paho.mqtt.client as mqtt
import threading
from playsound import playsound

# Main window
root = tk.Tk()
root.title("Interface dev")
root.geometry("2000x1000")
root.configure(background="white")

# Additional window
user_window = tk.Toplevel(root)
user_window.title("Interface user")
user_window.geometry("2000x1000")
user_window.configure(background="white")

# Configuration des épreuves
challenges = {
    f"challenge_{i}": {"image_before": None, "image_resolved": None, "status": False}
    for i in range(1, 11)
}
# Temps restant global
remaining_time = 3600  # 1 heure en secondes
timer_running = False # Variable pour contrôler l'état du timer

# Fonctions ---------------------------------------------------------------------------------------
# Fonction pour changer l'état d'une épreuve
def update_challenge(challenge_id):
    if challenge_id in challenges and timer_running:
        challenges[challenge_id]["status"] = True
        challenge_labels_dev[challenge_id].config(image=challenges[challenge_id]["image_resolved"], bg="white")
        challenge_labels_user[challenge_id].config(image=challenges[challenge_id]["image_resolved"], bg="white")


def apply_penalty():
    minutes = int(spin_minutes.get())
    seconds = int(spin_seconds.get())
    subtract_time(minutes, seconds)

# Fonction pour enlever 5 minutes au timer et afficher la pénalité
def subtract_time(minutes, secondes):
    global remaining_time, timer_running
    if timer_running:
        penalty_time = minutes * 60 + secondes  # Convertir les minutes en secondes
        remaining_time = max(0, remaining_time - penalty_time)  # Empêcher d'aller en dessous de 0
        
        if minutes != 0:
            penalty_win_label_dev.config(text=f"-{minutes} minutes \n -{secondes} secondes", fg="red")
            penalty_win_label_user.config(text=f"-{minutes} minutes \n -{secondes} secondes", fg="red")
        else:
            penalty_win_label_dev.config(text=f"-{secondes} secondes", fg="red")
            penalty_win_label_user.config(text=f"-{secondes} secondes", fg="red")
        
        # Laisser le texte affiché pendant 2 secondes avant de le retirer
        root.after(2000, lambda: penalty_win_label_dev.config(text=""))
        root.after(2000, lambda: penalty_win_label_user.config(text=""))

# Compte à rebours
def countdown():
    global remaining_time, timer_running
    while not timer_running:  # Attendre que le bouton "Start" soit cliqué
        time.sleep(0.1)
        root.update()
    while remaining_time >= 0 and timer_running:
        minutes, seconds = divmod(remaining_time, 60)
        timer_label_dev.config(text=f"{minutes:02}:{seconds:02}")
        timer_label_user.config(text=f"{minutes:02}:{seconds:02}")
        root.update()
        time.sleep(1)
        remaining_time -= 1

# Fonction pour démarrer le timer
def start_timer():
    global timer_running
    # playsound("univers/Bienvenue.mp3")
    clue_label_user.config(text=f"Bonne chance !", fg="green", font=("Helvetica", 50))
    time.sleep(3)
    clue_label_user.config(text=f"")
    timer_running = True

# Fonction pour arrêter le timer
def stop_timer():
    global timer_running
    timer_running = False

    # Afficher "Bravo !" en vert
    penalty_win_label_dev.config(text=f"Bravo !", fg="green")
    penalty_win_label_user.config(text=f"Bravo !", fg="green")

    playsound("univers/Victoire.mp3")
    

# MQTT callback pour recevoir des messages
def on_message(client, userdata, msg):
    global photo1, photo2
    message = msg.payload.decode()
    if message == "start":
        start_timer()

    if message.startswith("fail_"):
        match = re.match(r"fail_(\w+):(\w+)", message)
        if match:
            x, y = match.groups()
            subtract_time(int(x), int(y))

    if message.startswith("Poids:"):
        pattern = r"Poids: ([+-]?\d+\.\d+) g"
        p = float(re.search(pattern, message).group(1))

        # Mettre à jour le label avec du texte
        clue_text = f"\nPoids actuel : {p} g"
        clue_label_user.config(text=clue_text, image="", font=("Helvetica", 50), fg="blue", bg="white")

    if message.startswith("challenge_") and timer_running:
        update_challenge(message)
        if message == "challenge_1": # LEDs
            # Charger l'image
            image_path = "Images/Indices/Aide_fils.png"
            image = Image.open(image_path)  # Charger l'image
            image = image.resize((500, 550))  # Redimensionner l'image
            photo1 = ImageTk.PhotoImage(image)  # Convertir pour tkinter

            # Mettre à jour le label existant avec l'image
            clue_label_user.config(image=photo1)
        
        if message == "challenge_2": # Fils de couleur
            # Mettre à jour le label avec du texte
            clue_text = f"De combien de kg \n pourriez-vous avoir besoin ?"
            clue_label_user.config(text=clue_text, image="", font=("Helvetica", 50), fg="blue", bg="white")
            publish_message("go_challenge_poids")

        if message == "challenge_3": # Poids
            # Mettre à jour le label avec du texte
            clue_text = "Pepper voudrait qu'on lui touche la tête !"

            liste = ["Bear", "Zebra", "Elephant", "Chair", "Table", "Lamp", "Book", "Cup", "Plate", "Phone", "Backpack", "Charger",
                     "Chicken", "Ring", "Dog", "Cat", "Bird", "Bottle", "Clock", "Mirror", "Plant", "Jacket", "Shoes", "Hat", "Ball",
                     "Couch", "Bed", "Desk", "Shelf", "Toy", "Keyboard", "Mouse", "Window", "Door", "Remote", "Camera", "Vase",
                     "Glasses", "Airpods", "Basket"]
            
            # Format the list into a multi-line string (e.g., 5 items per line)
            formatted_list = "\n".join(", ".join(liste[i:i + 5]) for i in range(0, len(liste), 5))
            clue_label_user.config(text=formatted_list, image="", font=("Helvetica", 40), fg="blue", bg="white")

        if message == "challenge_4": # Pepper
            clue_label_user_right.config(text="", image="", font=("Helvetica", 50), fg="blue", bg="white")            
        
        if message == "challenge_6": # Hélice
            publish_message("go_challenge_fil")

            # Charger l'image
            image_path = "Images/Indices/code.png"
            image = Image.open(image_path)  # Charger l'image
            image = image.resize((500, 500))  # Redimensionner l'image
            photo2 = ImageTk.PhotoImage(image)  # Convertir pour tkinter

            # Mettre à jour le label existant avec l'image
            clue_label_user_right.config(image=photo2)


        if message == "challenge_7": # Fil métallique
            clue_label_user_right.config(text="Ecran boîtier gris actif", image="", font=("Helvetica", 50), fg="blue", bg="white")
            publish_message("go_ecran_2")


        if message == "challenge_8": # Vision
            clue_label_user.config(text="Ecran boîtier bleu actif", image="", font=("Helvetica", 50), fg="blue", bg="white")
            publish_message("go_ecran_1")


        if message == "challenge_10":  # Coffre
            stop_timer()

#--------------------------------------------------------------------------------------------------

# Affichages --------------------------------------------------------------------------------------

# Connexion au serveur
connect_label = tk.Label(root, text="", font=("Helvetica", 15), background="white")
connect_label.grid(row=5, column=0, columnspan=4, pady=30)

# Bouton Start
start_button_dev = tk.Button(root, text="Start", font=("Helvetica", 30), command=lambda: publish_message("start"))
start_button_dev.grid(row=1, column=5, columnspan=2)

# Timer central
timer_label_dev = tk.Label(root, text="60:00", font=("Helvetica", 200), fg="black", background="white")
timer_label_dev.grid(row=0, column=4, columnspan=4, pady=10)
timer_label_user = tk.Label(user_window, text="60:00", font=("Helvetica", 200), fg="black", background="white")
timer_label_user.grid(row=0, column=4, columnspan=4, pady=10)

# Ajoutez un label pour afficher la pénalité de temps sous le compte à rebours
penalty_win_label_dev = tk.Label(root, text="", font=("Helvetica", 50), background="white")
penalty_win_label_dev.grid(row=0, column=8, columnspan=3)
penalty_win_label_user = tk.Label(user_window, text="", font=("Helvetica", 50), background="white")
penalty_win_label_user.grid(row=0, column=8, columnspan=3)

# Charger les images et créer les icônes des épreuves
challenge_labels_dev = {}
challenge_labels_user = {}
for i, challenge_id in enumerate(challenges):
    # Charger les images (remplacez les chemins par vos fichiers PNG)
    image_white = Image.open(f"Images/Unresolved/white.png").resize((150, 150))
    image_before = Image.open(f"Images/Unresolved/{challenge_id}_before.png").resize((150, 150))
    image_resolved = Image.open(f"Images/Resolved/{challenge_id}_resolved.png").resize((150, 150))

    # Convertir en format compatible Tkinter
    challenges[challenge_id]["image_white"] = ImageTk.PhotoImage(image_white)
    challenges[challenge_id]["image_before"] = ImageTk.PhotoImage(image_before)
    challenges[challenge_id]["image_resolved"] = ImageTk.PhotoImage(image_resolved)

    # Créer un label pour afficher les images
    label_dev = tk.Label(root, image=challenges[challenge_id]["image_before"], background="white", borderwidth=0)
    label_dev.grid(row=2, column=i, padx=10, pady=10)
    challenge_labels_dev[challenge_id] = label_dev

    label_user = tk.Label(user_window, image=challenges[challenge_id]["image_white"], background="white", borderwidth=0)
    label_user.grid(row=1, column=i, padx=10, pady=10)
    challenge_labels_user[challenge_id] = label_user

# Cadres pour les indices
clue_label_user = tk.Label(user_window, background="white")
clue_label_user.grid(row=2, column=0, columnspan=5)
clue_label_user_right = tk.Label(user_window, background="white")
clue_label_user_right.grid(row=2, column=5, columnspan=5)



# Boutons pour valider les challenges en cas de panne capteur sur une des épreuves
for i, challenge_id in enumerate(challenges):
    challenge_btn = tk.Button(
        root, 
        text=f"{challenge_id}", 
        font=("Helvetica", 12), 
        command=lambda c_id=challenge_id: publish_message(c_id)  # Pass c_id explicitly
    )
    challenge_btn.grid(row=3, column=i, padx=10, pady=10)

# Texte "Retirer"
label_retirer = tk.Label(root, text="Retirer", font=("Helvetica", 14), bg="white")
label_retirer.grid(row=4, column=0, padx=5, pady=30)

# Spinbox pour les minutes (1 à 59, incrément de 1)
spin_minutes = tk.Spinbox(root, from_=1, to=59, increment=1, width=5, font=("Helvetica", 14))
spin_minutes.grid(row=4, column=1)

# Texte "minutes"
label_minutes = tk.Label(root, text="minutes", font=("Helvetica", 14), bg="white")
label_minutes.grid(row=4, column=2)

# Spinbox pour les secondes (0 à 55, incrément de 5)
spin_seconds = tk.Spinbox(root, from_=0, to=55, increment=5, width=5, font=("Helvetica", 14))
spin_seconds.grid(row=4, column=3)

# Texte "secondes"
label_seconds = tk.Label(root, text="secondes", font=("Helvetica", 14), bg="white")
label_seconds.grid(row=4, column=4)

# Bouton pour appliquer la pénalité
button_apply = tk.Button(root, text="Appliquer", font=("Helvetica", 14), command=apply_penalty)
button_apply.grid(row=4, column=5, padx=10)


# Gestion du serveur Mqtt -------------------------------------------------------------------------

# MQTT broker address and port
broker_address = "192.168.1.227"
broker_port = 1883

# # MQTT credentials
username = "escape"
password = "game"
topic = "escape_game/challenges"

# Create MQTT client
client = mqtt.Client()
client.on_message = on_message
client.username_pw_set(username, password)

def start_mqtt():
    while True:  # Boucle infinie pour tenter de se connecter
        try:
            print("Tentative de connexion au serveur MQTT...")
            connect_label.config(text="Tentative de connexion au serveur MQTT...")
            client.connect(broker_address, broker_port)
            print("Connecté au serveur MQTT.")
            connect_label.config(text="Connecté au serveur MQTT.")
            root.after(2000, connect_label.destroy)

            client.subscribe(topic)
            client.loop_forever()  # Démarrer la boucle pour gérer les messages
        except Exception as e:
            print(f"Erreur de connexion MQTT : {e}")
            connect_label.config(text=f"Erreur de connexion MQTT : {e}")
            print("Nouvelle tentative de connexion dans 5 secondes...")
            connect_label.config(text="Nouvelle tentative de connexion dans 5 secondes...")
            time.sleep(5)  # Attendre avant de réessayer

def publish_message(message):
    client.publish(topic, message)

mqtt_thread = threading.Thread(target=start_mqtt, daemon=True)
mqtt_thread.start()
#--------------------------------------------------------------------------------------------------

countdown_thread = threading.Thread(target=countdown, daemon=True)
countdown_thread.start()


# Run the application
root.mainloop()