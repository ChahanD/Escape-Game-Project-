#include "HX711.h"
#include <WiFi.h>
#include <PubSubClient.h>

// === Définition des broches du capteur de poids HX711 ===
#define LOADCELL_DOUT_PIN  5 // Connecté à DOUT du HX711
#define LOADCELL_SCK_PIN   4 // Connecté à SCK du HX711

HX711 scale;

// === WiFi et MQTT ===
const char* ssid = "CPE@IDIoTsLab";
const char* password = "Rob4student";

const char* mqtt_server = "192.168.1.227";
const int mqtt_port = 1883;
const char* mqtt_username = "escape";
const char* mqtt_password = "game";

WiFiClient espClient;
PubSubClient client(espClient);

// === Variables globales ===
float calibration_factor = 200; 
const float target_weight = 32.0; // poids cible
const float tolerance = 1.0; // tolérance ±1 g

bool task_completed = false; // Indicateur de tâche terminée
bool gameStarted = false; // Indicateur pour démarrer le jeu

void setup() {

  Serial.begin(115200);
  Serial.println("Appuyez sur + pour augmenter le facteur de calibration");
  Serial.println("Appuyez sur - pour le diminuer");

  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  scale.set_scale();
  scale.tare();

  long zero_factor = scale.read_average();
  Serial.print("Zero factor: ");
  Serial.println(zero_factor);
  
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(mqttCallback); // Associe le callback
}

// === Fonctions WiFi et MQTT ===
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
  
  // Vérification si le message est "go_challenge_poids"
  if (String(topic) == "escape_game/challenges" && message == "go_challenge_poids") {
    gameStarted = true; // Démarre le jeu quand "go_challenge_poids" est reçu
    Serial.println("Game started: go_challenge_poids received");
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    if (client.connect("ESP32Client", mqtt_username, mqtt_password)) {
      Serial.println("connected");
      client.subscribe("escape_game/challenges"); // S'abonner au topic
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
  if (task_completed) {
    return; // Arrêter les mesures si la tâche est terminée ou si le jeu n'a pas démarré
  }

  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  float weight = 0; // Déclare la variable ici pour qu'elle soit accessible dans toute la fonction

  if (gameStarted) {
    scale.set_scale(calibration_factor);
    weight = scale.get_units(1); // Lire le poids

    String Poids = "Poids: " + String(weight, 1) + " g";
    publishMessage(Poids);

    Serial.print("Poids: ");
    Serial.print(weight, 1);
    Serial.println(" g");

    Serial.print("Facteur de calibration actuel: ");
    Serial.println(calibration_factor);
  }

  // Vérification si le poids est dans la plage cible
  if (weight >= (target_weight - tolerance) && weight <= (target_weight + tolerance)) {
    Serial.println("Félicitations ! Le poids cible a été atteint.");
    publishMessage("challenge_3"); // Publie un message de succès
    task_completed = true; // Marquer la tâche comme terminée
    return; // Arrêter les mesures
  }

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

  delay(500);
}
