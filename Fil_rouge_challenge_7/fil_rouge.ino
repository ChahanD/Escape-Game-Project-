#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

// Remplissez avec vos informations réseau
const char* ssid = "CPE@IDIoTsLab"; // Nom de votre réseau Wi-Fi
const char* password = "Rob4student"; // Mot de passe Wi-Fi

// Broker MQTT
const char* mqtt_server = "192.168.1.227"; // Adresse IP du broker MQTT
const int mqtt_port = 1883; // Port du broker MQTT (par défaut 1883)
const char* mqtt_username = "escape";
const char* mqtt_password = "game";

WiFiClient espClient; // Client Wi-Fi
PubSubClient client(espClient); // Client MQTT

#define FIL_METAL_GPIO 4     // GPIO pour le fil métallique
#define HAUT_PARLEUR_GPIO 16 // GPIO pour le haut-parleur
#define FIL_FIN_CIRCUIT_GPIO 5    // GPIO pour le fil de fin de parcours

bool win = false;
bool gameStarted = false; // Flag to track if the game has started

void setup() {
  pinMode(FIL_METAL_GPIO, INPUT_PULLUP); // Détection du contact
  pinMode(HAUT_PARLEUR_GPIO, OUTPUT);    // Contrôle du haut-parleur
  pinMode(FIL_FIN_CIRCUIT_GPIO, INPUT_PULLUP);

  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(mqttCallback); // Set the callback function for incoming messages

  Serial.begin(115200);
  Serial.println("Fil rouge prêt !");
}

// Fonction de connexion Wi-Fi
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

  Serial.println("\nWiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

// Callback MQTT pour traiter les messages reçus
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  
  // Check if the message is "go_challenge_fil"
  if (String(topic) == "escape_game/challenges" && message == "go_challenge_fil") {
    gameStarted = true; // Start the game when "go_challenge_fil" is received
    Serial.println("Game started: go_challenge_fil received");
  }
}

void reconnect() {
  // Reconnexion MQTT
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    if (client.connect("ESP32Client", mqtt_username, mqtt_password)) {
      Serial.println("connected");
      // Subscribe to the topic after connecting
      client.subscribe("escape_game/challenges");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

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

  // Check if the game has started
  if (gameStarted) {
    if (digitalRead(FIL_METAL_GPIO) == LOW && !win) { // Collision détectée
      Serial.println("Collision détectée !");
      publishMessage("fail_0:10");
      digitalWrite(HAUT_PARLEUR_GPIO, HIGH);  // turn the LED on (HIGH is the voltage level)
      delay(500);                      // wait for a second
      digitalWrite(HAUT_PARLEUR_GPIO, LOW);   // turn the LED off by making the voltage LOW
      delay(500); 
    }
    if (digitalRead(FIL_FIN_CIRCUIT_GPIO) == LOW && !win) {
      Serial.println("Parcours terminé !");
      publishMessage("challenge_7");
      digitalWrite(HAUT_PARLEUR_GPIO, HIGH);  // turn the LED on (HIGH is the voltage level)
      delay(100);                      // wait for a second
      digitalWrite(HAUT_PARLEUR_GPIO, LOW);   // turn the LED off by making the voltage LOW
      delay(100);
      digitalWrite(HAUT_PARLEUR_GPIO, HIGH);  // turn the LED on (HIGH is the voltage level)
      delay(100);                      // wait for a second
      digitalWrite(HAUT_PARLEUR_GPIO, LOW);   // turn the LED off by making the voltage LOW
      delay(100);
      digitalWrite(HAUT_PARLEUR_GPIO, HIGH);  // turn the LED on (HIGH is the voltage level)
      delay(100);                      // wait for a second
      digitalWrite(HAUT_PARLEUR_GPIO, LOW);   // turn the LED off by making the voltage LOW
      delay(1000);

      win = true;
    }
  }
}
+