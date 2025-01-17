#include <WiFi.h>
#include <PubSubClient.h>

// Define sensor and LED pins
const int sensorPin = 4; // Digital pin for GP2Y0D810Z0F OUT
const int ledPin = LED_BUILTIN; // Built-in LED on the board
bool sent = false;

// Remplissez avec vos informations réseau
const char* ssid = "CPE@IDIoTsLab"; // Nom de votre réseau Wi-Fi
const char* password = "Rob4student"; // Mot de passe Wi-Fi

// Broker MQTT
const char* mqtt_server = "192.168.1.227";
const int mqtt_port = 1883; // Port du broker MQTT

const char* mqtt_username = "escape";
const char* mqtt_password = "game";

WiFiClient espClient; // Client Wi-Fi
PubSubClient client(espClient); // Client MQTT

void setup() {
  pinMode(sensorPin, INPUT); // Set sensor pin as input
  pinMode(ledPin, OUTPUT);   // Set built-in LED pin as output
  digitalWrite(ledPin, HIGH); // Turn off LED (active LOW)
  Serial.begin(115200);        // Initialize serial monitor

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
void publishMessage() {
 String message = "challenge_6"; // Message à envoyer
 if (client.publish("escape_game/challenges", message.c_str())) {
 Serial.println("Message envoyé avec succès");
 sent = true;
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
  if (sensorState == LOW && !sent) {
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
