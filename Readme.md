# Escape Game

## Epreuves

Ci-dessous vous trouverez l'enchaînement des épreuves :  
<img src="data_readme/epreuves.png" width="300">


### Jeu de LED

**Entrée** : Cette épreuve ne nécessite pas d'indices ou de matériel \
**Sortie** : L'interface affiche des instructions pour l'épreuve des câbles de couleur

**Materiel** :
 - 4 LED de couleurs
 - 4 boutons
 - Un esp32 beetle-C6
 - Un boîtier imprimé en 3D

**Photos** :

<img src="data_readme/LED.jpg" width="300">

------------------------------------

### Câbles de couleur

**Entrée** : Il faut la fiche d'indice affichée sur l'interface \
**Sortie** : L'écran sur le boîtier affiche le poids à atteindre pour l'épreuve capteur poids

**Materiel** :
 - 10 câbles (de couleurs différentes) et 10 résistances pull-up
 - Un esp32 display TTGO
 - Un boîtier imprimé en 3D
 

**Photos** :

<img src="data_readme/cables.jpg" width="300">

------------------------------------

### Capteur poids

**Entrée** : Le poids à atteindre indiqué sur l'interface \
**Sortie** : 

**Materiel** :

**Photos** :

------------------------------------

### Bras Scara

**Entrée** : \
**Sortie** : 

**Materiel** :
 - Un bras robotisé Scara

**Photos** :

------------------------------------

### Labyrinthe

**Entrée** : Cette épreuve ne nécessite pas d'indices ou de matériel \
**Sortie** : On récupère une hélice pour l'épreuve de l'hélice ainsi qu'une liste de mots pour l'épreuve du Pepper

**Materiel** :
  - Un capteur infrarouge POLOLU-1134 pour détecter la sortie de l'hélice
  - Un esp32 beetle-C6 pour gérer le capteur
  - Une planche de plexiglass
  - Une planche de bois fine
  - Une pièce imprimée en 3D pour cacher le capteur de sortie et caler l'esp32 et le capteur
  - Des supports en bois pour tenir le labyrinthe à la verticale
  - Des murs imprimés en 3D

**Photos** :

<img src="data_readme/labyrinthe_face.jpg" width="300">
<img src="data_readme/labyrinthe_back.jpg" width="300">

------------------------------------

### Pepper

**Entrée** : La liste des mots récupérée grâce au labyrinthe \
**Sortie** : Une partie de la liste des animaux/objets de coco.names pour l'épreuve de vision

**Materiel** :
 - Un robot Pepper
 - Un ordinateur connecté en ethernet au robot

**Photos** :

<img src="data_readme/pepper.jpg" width="250">

------------------------------------

### Hélice

**Entrée** : Il faut récuperer l'hélice et la brancher au moteur \
**Sortie** : On obtient un code à 5 chiffres permettant de récuperer le crochet de l'épreuve du fil métallique securisé par un cadenas à code

**Materiel** :
  - Un esp32 beetle-c6
  - 6 LED rouges avec 6 résistances de 220 Ohms
  - Un servo-moteur
  - Une boite imprimée en 3D
  - Une hélice avec un coté pour mettre un aimant et l'autre coté pour fixer au moteur
  - Un adaptateur moteur/hélice imprimé en 3D

**Photos** :

<img src="data_readme/boite_helice.jpg" width="300">

<img src="data_readme/adaptateur_moteur.jpg" width="100">
<img src="data_readme/adaptateur_helice.jpg" width="109">

------------------------------------

### Fil métallique

**Entrée** :  Alimentation des câbles et code pour dévérouiller le cadena\
**Sortie** : Allume 1 écran 

**Materiel** :
  - fil de fer
  - 1 esp32 beetle-c6
  - 1 résistance 470 ohm
  - 1 transistor NPN (2222A)
  - 1 beeper actif
  - 1 cadena

**Photos** :

<img src="data_readme/fil_fer.jpg" width="300">


------------------------------------

### Ecrans symboles

**Entrée** :  Allumage des écrans\
**Sortie** : Chaque écran affiche deux des numéros du code à 4 chiffres pour l'ouverture du coffre

**Materiel** :
 - 2 esp32 display TTGO
 - 8 boutons avec 8 résistances
 - Deux boîtiers imprimés en 3D

**Photos** :

<img src="data_readme/ecrans_symboles.jpg" width="300">

------------------------------------

### Vision

**Entrée** : Liste d'animaux/objets et indices sur les animaux à placer et leur position \
**Sortie** : Allumage d'un des écrans pour l'épreuve des écrans symboles

**Materiel** :
 - Un ordinateur
 - Une caméra
 - Des figurines d'animaux
 - Une boite pour positionner les animaux

**Photos** :

<img src="data_readme/vision_epreuve.gif" width="300">

------------------------------------

### Coffre trésor

**Entrée** : Code donné en deux parties par l'épreuve des écrans symboles \
**Sortie** : Ouverture du coffre et accès au trésor

**Materiel** :
 - Un coffre imprimé en 3D
 - Un couvercle imprimé en 3D ouvrable grâĉe à un servomoteur
 - Un pavé numérique pour entrer le code
 - Deux LED, une rouge lorsque le code est faux, une verte lorsqu'il est bon
 - Un esp32 beetle-C6

**Photos** :

<img src="data_readme/coffre_ferme.jpg" width="300">
<img src="data_readme/coffre_ouvert.jpg" width="300">

------------------------------------

## Interface

### Serveur Mqqt
On utilise un ESP32 comme serveur mqqt en passant par le réseau wifi de la salle de robotique.

**Spécificités** : 

> Connexion au Wifi de la salle de robotique de CPE Lyon `CPE@IDIoTsLab`\
> Adresse IP de l'esp32 comme broker : `192.168.1.227`\
> Port du broker : `1883`\
> Connexion au serveur sécurisée par un nom d'utilisateur `escape` et un mot de passe `game`\
> Création d'un topic `escape_game/challenges`

Commandes gérées par le code `interface.py` dans le topic `escape_game/challenges` :

 - start : démarrage du compteur à rebours
 - fail_x_y : retrait de x minutes et y secondes sur le compteur
 - challenge_x : challenge validé et indices si besoin
 - challenge_10 : coffre ouvert -> arrêt compteur

Lorsque l'utilisateur gagne une épreuve, il faut envoyer "challenge_x" avec x le numéro de l'épreuve dans le topic:

    # Jeu de LEDS --> "challenge_1"
    # Débrancher les câbles colorés --> "challenge_2"
    # Capteur de poids --> "challenge_3"
    # Bras scara --> "challenge_4"
    # Labyrinthe --> "challenge_5"
    # Hélice --> "challenge_6"
    # Fil métallique --> "challenge_7"
    # Ecrans symboles --> "challenge_8"
    # Vision par ordinateur --> "challenge_9"
    # Pepper --> "challenge_10"
    # Coffre avec cervo --> "challenge_11"

Pour connecter les esp32 au serveur MQTT :

```cpp
#include <WiFi.h>
#include <PubSubClient.h>   // Librairie à télecharger

// Informations WiFi salle robotique
const char* ssid = "CPE@IDIoTsLab";
const char* password = "Rob4student";

// Broker MQTT
const char* mqtt_server = "192.168.1.227"; // IP de l'esp32 serveur
const int mqtt_port = 1883; // Port du broker MQTT

// Protection de la connexion par id et mdp
const char* mqtt_username = "escape";
const char* mqtt_password = "game";

// Création des objets WiFi et MQTT
WiFiClient espClient;
PubSubClient client(espClient);

void setup(){
  // Ajouter
  setup_wifi();
  client.setServer(mqtt_server, 1883);
}

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  // Loop until we're reconnected
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // Attempt to connect
     if (client.connect("ESP32Client", mqtt_username, mqtt_password)) { 
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      // Wait 5 seconds before retrying
      delay(5000);
    }
  }
}

// Fonction de publication du message MQTT
void publishMessage(String message) {
 if (client.publish("escape_game/challenges", message.c_str())) {
 Serial.println("Message envoyé avec succès");
 } else {
 Serial.println("Erreur d'envoi du message");

 }
}

void loop() {

  // Vérifie si le client MQTT est toujours connecté, sinon reconnecte
  if (!client.connected()) {
  reconnect();
  }
  client.loop(); // Gère la communication avec le broker MQTT

  # Dans la condition de victoire, ajouter
  publishMessage("challenge_x"); //x = votre numero de challenge


  delay(100); // Delay for stability
}

```

## Univers

### *Thème : "Le Laboratoire du Futur : Réactiver Nova"*

---

### *Contexte :*
L’intelligence artificielle Nova, responsable de la gestion des robots du laboratoire RoboGenesis, est tombée en panne à cause d’un sabotage. Si elle n’est pas réactivée rapidement, tous les robots du laboratoire se mettront en mode défaillance, provoquant des dégâts irréparables.

Votre mission est de progresser dans le laboratoire pour récupérer les modules nécessaires et réactiver Nova. La clé finale pour accéder à son système principal est enfermée dans un coffre sécurisé.

---

### *Épreuve 1 : "Réinitialiser le système énergétique – Jeu de LED"*
- *Narration :* Le laboratoire est plongé dans l’obscurité. La première étape consiste à rétablir l’alimentation pour débloquer l’accès aux systèmes de Nova.
- *Mécanique :*
  - Un tableau avec des LEDs que les joueurs doivent allumer dans une séquence précise, basée sur des indices affichés sur une feuille ou un panneau.
- *Résultat :* Lorsque la bonne séquence est activée, les lumières principales s’allument, signalant que l’énergie est restaurée.

---

### *Épreuve 2 : "Réparer les circuits – Débrancher les câbles colorés"*
- *Narration :* Des circuits corrompus provoquent des surcharges. Les joueurs doivent localiser et débrancher les câbles défectueux pour stabiliser le laboratoire.
- *Mécanique :*
  - Plusieurs câbles de couleurs différentes sont connectés à un panneau. Les joueurs doivent suivre un schéma pour débrancher les bons câbles dans le bon ordre.
- *Résultat :* Une lumière ou un son indique que les circuits sont stabilisés, ouvrant l’accès à l’épreuve suivante.

---

### *Épreuve 3 : "Calibration des capteurs – Capteur de poids"*
- *Narration :* Le système de sécurité du laboratoire nécessite un calibrage des capteurs. Les joueurs doivent équilibrer des poids sur une balance pour obtenir une mesure précise.
- *Mécanique :*
  - Les joueurs disposent de plusieurs objets de poids différents et doivent atteindre un poids cible affiché sur un écran.
- *Résultat :* Une fois le poids exact atteint, une lumière verte s’allume et débloque l’accès à Nova.

---

### *Épreuve 4 : "Interagir avec Nova – Parler/Toucher Pepper"*
- *Narration :* Nova, sous la forme d’un robot Pepper, teste vos intentions. Pour gagner sa confiance, vous devez répondre à ses énigmes et suivre ses instructions.
- *Mécanique :*
  - Pepper pose des questions (via API OpenAI) ou demande des interactions simples (toucher sa tête, sa main, etc.).
- *Résultat :* Une fois les bonnes réponses données, Pepper délivre un indice pour la prochaine étape.

---

### *Épreuve 5 : "Surveillance par drone – QR Code"*
- *Narration :* Nova a caché des données critiques dans une zone surveillée par un drone. Vous devez guider le drone pour scanner un QR Code et récupérer les informations.
- *Mécanique :*
  - Les joueurs contrôlent un drone pour explorer une zone et scanner un QR Code visible uniquement depuis une position précise.
- *Résultat :* Le QR Code révèle un code ou un indice pour l’épreuve suivante.

---

### *Épreuve 6 : "Labyrinthe mécanique – Récupérer l’objet clé"*
- *Narration :* Une pièce essentielle au redémarrage de Nova est tombée dans un labyrinthe complexe. Vous devez la récupérer en suivant les instructions logiques fournies par Pepper.
- *Mécanique :*
  - Les joueurs utilisent une tablette ou Pepper pour contrôler un robot qui doit naviguer dans un labyrinthe et attraper un objet.
- *Résultat :* Une fois l’objet récupéré, il peut être utilisé dans l’épreuve suivante.

---

### *Épreuve 7 : "Refroidir le laboratoire – Hélice et LED (Souffle)"*
- *Narration :* Le système de refroidissement du laboratoire est défaillant. Vous devez générer assez d’énergie par le souffle pour réactiver les ventilateurs.
- *Mécanique :*
  - Les joueurs soufflent dans une hélice équipée d’un capteur de flux d’air. Les LEDs indiquent la progression.
- *Résultat :* Une fois le souffle suffisant, un ventilateur s’active et une lumière verte s’allume, signalant que le laboratoire est stabilisé.

---

### *Épreuve 8 : "Synchronisation des écrans – STM32 Display"*
- *Narration :* Pour accéder au système central de Nova, vous devez synchroniser deux écrans. Une personne doit lire les bons symboles et l’autre les sélectionner correctement.
- *Mécanique :*
  - Deux écrans STM32 affichent des symboles différents. Les joueurs doivent communiquer pour appuyer sur les bons symboles dans le bon ordre.
- *Résultat :* Une fois synchronisés, une porte ou une lumière s’ouvre, permettant d’accéder au coffre.

---

### *Épreuve 9 : "Réactiver Nova – Coffre à combinaison (servo)"*
- *Narration :* La clé pour réactiver Nova est enfermée dans un coffre verrouillé. C’est la dernière étape !
- *Mécanique :*
  - Le coffre est équipé d’un servo motorisé et s’ouvre uniquement lorsque les joueurs trouvent la bonne combinaison. Les indices pour le code ont été disséminés dans les épreuves précédentes.
- *Résultat :* Une fois le coffre ouvert, les joueurs recoivent des bonbons.

### Répartition : 

- Epreuve 1 : Chahan et Tom
- Epreuve 2 : Alice et Julie
- Epreuve 3 : Alice et Julie
- Epreuve 4 : Heather
- Epreuve 5 : Tom et Chahan
- Epreuve 6 : Heather et Lauria
- Epreuve 7 : Lauria et Heather 
- Epreuve 8 : 
- Epreuve 9 : 


### Solutions
Voir comment résoudre chaque épreuve dans le fichier [solutions.txt]()