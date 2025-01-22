# README - Épreuve du Coffre

## **Introduction**

Cette épreuve fait partie d'une salle d'évasion où les joueurs doivent ouvrir un coffre en saisissant un code secret à l'aide d'un clavier matriciel. Le système utilise un servomoteur pour contrôler l'ouverture/fermeture du coffre et des LEDs pour indiquer la réussite ou l'échec. L'épreuve est intégrée dans un système global grâce à un serveur MQTT, qui permet de transmettre les états (succès ou échec) au reste des épreuves.

---

## **Matériel Utilisé**

1. **ESP32** :
   - Microcontrôleur pour gérer l'épreuve.
   - Connecté au clavier, au servomoteur, aux LEDs et au réseau WiFi.

2. **Clavier Matriciel 4x3** :
   - Permet la saisie du code par les joueurs.
   - Assignation des touches (0-9, `*`, `#`).

3. **Servomoteur** :
   - Modèle contrôlé en PWM (Pulse Width Modulation).
   - Position à 0° : coffre ouvert.
   - Position à 90° : coffre fermé.

4. **LEDs (Rouge et Verte)** :
   - LED Verte : Indique le succès (ouverture/fermeture correcte).
   - LED Rouge : Indique un échec (code incorrect).

5. **WiFi et Broker MQTT** :
   - **WiFi** : Pour connecter l'ESP32 au réseau.
   - **Broker MQTT** : Communication entre l'épreuve et le serveur pour signaler les résultats.

6. **Câblage GPIO** :
   - Pins du clavier : GPIO 4, 5, 6, 7 (lignes), 20, 19, 16 (colonnes).
   - LED Verte : GPIO 22.
   - LED Rouge : GPIO 21.
   - Servomoteur : GPIO 23.

---

## **Technologies Utilisées**
1. **Arduino Framework** :
   - Langage de programmation pour ESP32.
   - Bibliothèques utilisées :
     - `Keypad.h` : Gestion du clavier matriciel.
     - `ESP32Servo.h` : Contrôle du servomoteur.
     - `WiFi.h` et `PubSubClient.h` : Connexion réseau et MQTT.

2. **MQTT (Message Queuing Telemetry Transport)** :
   - Protocole léger de communication.
   - Permet de publier des messages (`challenge_10`, `challenge_ferme`) indiquant l'état de l'épreuve.

---

## **Fonctionnalités Principales**
1. **Saisie et Validation du Code** :

   - Les joueurs saisissent un code à l'aide du clavier.
   - Le code est validé en appuyant sur `#`.
   - Si correct :
     - Le coffre s'ouvre (ou se ferme).
     - La LED Verte s'allume.
     - Un message de succès est publié via MQTT.
   - Si incorrect :
     - La LED Rouge s'allume.

2. **Reconnexion WiFi et MQTT** :
   - En cas de déconnexion, l'ESP32 tente automatiquement de se reconnecter au réseau ou au broker MQTT.

3. **Limitation de la Longueur du Code** :
   - Les codes saisis sont limités à 4 chiffres pour éviter les erreurs.

4. **Réinitialisation Manuelle** :
   - En appuyant sur `*`, le code saisi est réinitialisé.

---

## **Points Importants dans le Code**
### **1. Détection des Touches du Clavier**

Il est possible de détecter les touches du clavier matriciel à l'aide de la bibliothèque `Keypad.h`. Voici un extrait du code :

```cpp
char key = keypad.getKey(); // Lecture de la touche à instant t
if (key >= '0' && key <= '9') {
    enteredCode += key; // Ajout au code saisi
}
```
- Permet de capturer et d’ajouter chaque touche au code en cours.

### **2. Validation du Code**

Affiche le code saisi et vérifie s'il correspond au code secret :

```cpp
if (key == '#') {
    if (enteredCode == SECRET_CODE) {
        ouvrirCoffre(); // Succès : ouvrir le coffre
        allumerLed(LED_VERTE);
        publishMessage("challenge_10");
    } else {
        allumerLed(LED_ROUGE); // Échec : allumer LED rouge
    }
    enteredCode = ""; // Réinitialisation
}
```
- Appuyer sur `#` déclenche la vérification et les actions correspondantes.

### **3. Contrôle du Coffre (Servomoteur)**
```cpp
void ouvrirCoffre() {
    servo.write(0); // Position d'ouverture
    coffreOuvert = true;
}
void fermezCoffre() {
    servo.write(90); // Position de fermeture
    coffreOuvert = false;
}
```
- Contrôle précis de l’ouverture/fermeture grâce au signal PWM.

### **4. Communication MQTT**
```cpp
publishMessage("challenge_10");
```
- Publie un message MQTT sur le topic `escape_game/challenges` pour signaler la réussite.

### **5. Indication LED**

Pour la gestion des LEDs :

```cpp
void allumerLed(int led) {
    digitalWrite(LED_VERTE, LOW); // Éteint les LEDs
    digitalWrite(LED_ROUGE, LOW);
    digitalWrite(led, HIGH); // Allume la LED spécifiée
}
```
- Assure que seule la LED appropriée est allumée à chaque état.

---

## **Flux de l'Épreuve**
1. Initialisation du WiFi, MQTT, clavier et LEDs.
2. Attente de la saisie d’un code via le clavier.
3. Validation avec `#` :
   - Si correct : Ouverture/Fermeture du coffre, message MQTT, LED Verte.
   - Si incorrect : LED Rouge.
4. Réinitialisation automatique ou manuelle du code saisi.

Voici l'organigramme de l'épreuve :

![Organigramme](../data_readme/algo_coffre.png)

---

## **Améliorations Possibles**
- Ajouter un buzzer pour indiquer les actions (succès, échec, saisie).
- Intégrer un écran LCD pour afficher des messages ou des indices.