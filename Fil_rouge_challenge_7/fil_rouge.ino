#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

// Remplissez avec vos informations réseau
const char* ssid = "CPE@IDIoTsLab"; // Nom de votre réseau Wi-Fi
const char* password = "Rob4student"; // Mot de passe Wi-Fi

// Broker MQTT (ici avec un broker local, mais vous pouvez utiliser des brokers publics comme test.mosquitto.org)
const char* mqtt_server = "192.168.1.120"; // Exemple : "test.mosquitto.org"
const int mqtt_port = 1883; // Port du broker MQTT (par défaut 1883)

WiFiClient espClient; // Client Wi-Fi
PubSubClient client(espClient); // Client MQTT

#define FIL_METAL_GPIO 4     // GPIO pour le fil métallique
#define HAUT_PARLEUR_GPIO 16 // GPIO pour le haut-parleur
#define FIL_FIN_CIRCUIT_GPIO 5    // GPIO pour le fil de fin de parcours

bool win = false;

void setup() {
  pinMode(FIL_METAL_GPIO, INPUT_PULLUP); // Détection du contact
  pinMode(HAUT_PARLEUR_GPIO, OUTPUT);    // Contrôle du haut-parleur
  pinMode(FIL_FIN_CIRCUIT_GPIO, INPUT_PULLUP);

  Serial.begin(115200);
  Serial.println("Fil rouge prêt !");
}

// Fonction de connexion Wi-Fi
void setup_wifi() {
 delay(10);
 // Connexion au réseau Wi-Fi
 Serial.print("Connexion au WiFi...");
 WiFi.begin(ssid, password);
 
 while (WiFi.status() != WL_CONNECTED) {
 delay(1000);
 Serial.print(".");
 }
 Serial.println("Connecté au WiFi");
}

// Fonction de connexion au broker MQTT
void reconnect() {
 // Boucle jusqu'à ce que l'ESP32 soit connecté au broker MQTT
 while (!client.connected()) {
 Serial.print("Connexion au broker MQTT...");
 if (client.connect("ESP32Client")) {
 Serial.println("Connecté au broker");
 } else {
 Serial.print("Erreur, tentative dans 5 secondes...");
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
  // if (!client.connected()) {
  // reconnect();
  // }
  // client.loop(); // Gère la communication avec le broker MQTT

  if (digitalRead(FIL_METAL_GPIO) == LOW && !win) { // Collision détectée
    Serial.println("Collision détectée !");
    // publishMessage("fail_fil_rouge");
    tone(HAUT_PARLEUR_GPIO, 392.00, 200);
    tone(HAUT_PARLEUR_GPIO, 369.99, 300);
    tone(HAUT_PARLEUR_GPIO, 349.23, 300);
    tone(HAUT_PARLEUR_GPIO, 329.63, 500);
    delay(1500); // Attente pour éviter la répétition
  }
  if (digitalRead(FIL_FIN_CIRCUIT_GPIO) == LOW && !win) {
    Serial.println("Parcours terminé !");
    // publishMessage("challenge_7");
    tone(HAUT_PARLEUR_GPIO, 261.63, 200);
    tone(HAUT_PARLEUR_GPIO, 329.63, 200);
    tone(HAUT_PARLEUR_GPIO, 392.00, 200);
    tone(HAUT_PARLEUR_GPIO, 523.25, 500);
    win = true;
  }
}

