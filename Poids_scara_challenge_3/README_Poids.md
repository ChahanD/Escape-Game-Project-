# **README - Épreuve du Poids**

## **Introduction**

L'épreuve du poids est un défi interactif où les participants doivent atteindre un poids précis (32 g) en utilisant des objets fournis. Le système utilise un capteur de poids **HX711** pour mesurer en temps réel les objets placés sur une balance, avec une tolérance de ±1 g. Lorsqu'un poids correct est détecté, un message est envoyé au serveur via le protocole **MQTT** pour valider l'épreuve.

## **Matériel Utilisé**

### **Matériel Électronique :**
- **ESP32** : Microcontrôleur pour exécuter le programme, gérer les communications WiFi et MQTT.
- **Capteur de poids HX711** : Mesure de précision des objets placés sur la balance.
  - **DOUT** connecté au GPIO 5 de l’ESP32.
  - **SCK** connecté au GPIO 4 de l’ESP32.
- **Alimentation** : Pour le capteur et l’ESP32.

## **Technologies Utilisées**

### **Logiciel :**
1. **WiFi** : Pour connecter l'ESP32 au réseau local (SSID et mot de passe configurés).
2. **Protocole MQTT** : 
   - Communication entre l'ESP32 et le serveur central.
   - Validation des succès ou échecs.
3. **Bibliothèque HX711** : Lecture des données du capteur de poids.
4. **Serial Communication** : 
   - Pour ajuster le facteur de calibration via le port série.

### **Protocoles et Bibliothèques :**
- **PubSubClient** : Gestion du client MQTT pour publier et recevoir des messages.
- **WiFi.h** : Gestion de la connexion réseau.
- **HX711.h** : Interface pour le capteur de poids.

## **Fonctionnement Global**

### **Étapes de l'Épreuve :**
1. **Initialisation :**
   - Calibration initiale du capteur avec un facteur défini (`calibration_factor`).
   - Attente du signal MQTT (`go_challenge_poids`) pour démarrer l'épreuve.
   - Affichage des mesures via le port série.

2. **Mesure en Temps Réel :**
   - Le poids est mesuré en continu.
   - Les valeurs sont publiées sur le serveur MQTT.

3. **Validation :**
   - Si le poids détecté est dans la plage [31 g - 33 g], un message de succès est envoyé : `challenge_3`.
   - Sinon, les participants peuvent ajuster les objets pour atteindre le poids cible.

4. **Calibration Dynamique :**
   - Les participants peuvent ajuster le facteur de calibration via le terminal série (`+` pour augmenter, `-` pour diminuer).

## **Détails des Codes Importants**

### **1. Gestion de la Calibration**
**Code :**
```cpp
if (Serial.available()) {
    char input = Serial.read();
    if (input == '+') {
      calibration_factor += 10;
      Serial.println("Facteur de calibration augmenté.");
    } else if (input == '-') {
      calibration_factor -= 10;
      Serial.println("Facteur de calibration diminué.");
    }
}
```

**Explication :**
- Permet d'ajuster dynamiquement la précision des mesures.
- Les valeurs sont modifiées en incréments ou décréments de 10.

---

### **2. Mesure et Tolérance**
**Code :**
```cpp
if (weight >= (target_weight - tolerance) && weight <= (target_weight + tolerance)) {
    Serial.println("Félicitations ! Le poids cible a été atteint.");
    publishMessage("challenge_3");
    task_completed = true;
}
```

**Explication :**
- Vérifie si le poids mesuré est dans la plage cible [31 g - 33 g].
- Si oui, un message MQTT valide l'épreuve.

### **3. Publication MQTT**
**Code :**
```cpp
void publishMessage(String message) {
  if (client.publish("escape_game/challenges", message.c_str())) {
    Serial.println("Message envoyé avec succès");
  } else {
    Serial.println("Erreur d'envoi du message");
  }
}
```

**Explication :**
- Envoie les informations (succès, poids actuel) au serveur.
- Utilise le protocole MQTT pour la communication.

### **4. Gestion de l'Épreuve via MQTT**
**Code :**
```cpp
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  if (String(topic) == "escape_game/challenges" && message == "go_challenge_poids") {
    gameStarted = true;
    Serial.println("Game started: go_challenge_poids received");
  }
}
```

**Explication :**
- Démarre l'épreuve lorsqu'un message spécifique (`go_challenge_poids`) est reçu via MQTT.
- Le serveur contrôle l'état de l'épreuve.

## **Indications pour les Participants**

1. **Initialisation :**
   - La balance est calibrée par défaut, mais elle peut être ajustée dynamiquement via le terminal série (`+` ou `-`).
   - Une fois l'épreuve démarrée, les mesures sont affichées en temps réel.

2. **Résolution :**
   - Placez des objets sur la balance jusqu'à atteindre le poids cible.
   - Référez-vous au port série pour vérifier les mesures.

3. **Validation :**
   - Si le poids est correct, le message "challenge_3" est envoyé au serveur pour valider la réussite.

## **Améliorations Possibles**
- **Écran OLED ou TFT** : Ajouter un écran pour afficher le poids en temps réel directement sur l'ESP32.
- **Indicateur LED** : Allumer une LED verte pour indiquer la réussite ou une LED rouge pour signaler un échec.
- **Ajustement automatique de la calibration** : Implémenter un système de calibration automatique au démarrage.