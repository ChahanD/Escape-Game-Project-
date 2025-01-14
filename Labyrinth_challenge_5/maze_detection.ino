#include <WiFi.h>
#include <PubSubClient.h>

// Define sensor and LED pins
const int sensorPin = 4; // Digital pin for GP2Y0D810Z0F OUT
const int ledPin = LED_BUILTIN; // Built-in LED on the board

// Remplissez avec vos informations réseau
const char* ssid = "CPE@IDIoTsLab"; // Nom de votre réseau Wi-Fi
const char* password = "Rob4student"; // Mot de passe Wi-Fi

// Broker MQTT (ici avec un broker local, mais vous pouvez utiliser des brokers publics comme test.mosquitto.org)
const char* mqtt_server = "192.168.1.120"; // Exemple : "test.mosquitto.org"
const int mqtt_port = 1883; // Port du broker MQTT (par défaut 1883)

WiFiClient espClient; // Client Wi-Fi
PubSubClient client(espClient); // Client MQTT

void setup() {
  pinMode(sensorPin, INPUT); // Set sensor pin as input
  pinMode(ledPin, OUTPUT);   // Set built-in LED pin as output
  digitalWrite(ledPin, HIGH); // Turn off LED (active LOW)
  Serial.begin(9600);        // Initialize serial monitor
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
void publishMessage() {
 String message = "challenge_6"; // Message à envoyer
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

  // Read the sensor output
  int sensorState = digitalRead(sensorPin);

  // Print sensor state to serial monitor
  Serial.print("Sensor State: ");
  Serial.println(sensorState);

  // Control the LED based on sensor output
  if (sensorState == LOW) {
    // Object detected
    digitalWrite(ledPin, LOW); // Turn on LED (active LOW)
    Serial.println("Object detected!");
    publishMessage();
  } else {
    // No object detected
    digitalWrite(ledPin, HIGH); // Turn off LED
    Serial.println("No object detected.");
  }

  delay(100); // Delay for stability
}
