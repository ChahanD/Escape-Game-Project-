#include <WiFi.h>
#include <PubSubClient.h>


const int ledPins[] = {16,19,7,21,22,20};
const int numLed = 6;
const int pinVolt = 4;

bool win = false; // Variable pour vérifier l'état des LEDs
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
 for (int i = 0; i< numLed; i++){
 pinMode(ledPins[i], OUTPUT);
 digitalWrite(ledPins[i], LOW);
 }
 pinMode(pinVolt, INPUT);
 Serial.begin(115200);
 setup_wifi(); // Connexion au Wi-Fi
 client.setServer(mqtt_server, mqtt_port); // Configuration du serveur MQTT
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

void loop(){
 float Voltage = analogRead(pinVolt);

 Serial.println("tension");
 Serial.print(Voltage);

 //Vérifie si le client MQTT est toujours connecté, sinon reconnecte
 if (!client.connected()) {
 reconnect();
 }
 client.loop(); // Gère la communication avec le broker MQTT
 
 manageLeds(Voltage);
 delay(10);
}


void victoire(){ 
 // Si les 6 LEDs restent allumées pendant plus de 3 secondes, afficher "gagner"
 if (win) {
 Serial.println("Gagner");
 publishMessage();
 blinkAllLeds(3); // Clignote 3 fois toutes les LEDs
 delay(3000); // Attendre que "gagner" soit lu
 resetLeds(); // Réinitialiser les LEDs
 }

}

void manageLeds(float Voltage) {
 // Gérer l'état des LEDs en fonction de la tension lue
 bool ledsState[numLed] = {false, false, false, false, false, false}; // Tableau pour suivre l'état des LEDs


 
 if (Voltage >= 800) ledsState[0] = true;
 if (Voltage >= 1000) ledsState[1] = true;
 if (Voltage >= 1200) ledsState[2] = true;
 if (Voltage >= 1400) ledsState[3] = true;
 if (Voltage >= 1600) ledsState[4] = true;
 if (Voltage >= 1800) ledsState[5] = true;

 // Allume ou éteint les LEDs en fonction de l'état du tableau
 for (int i = 0; i < numLed; i++) {
 digitalWrite(ledPins[i], ledsState[i] ? HIGH : LOW);
 }

 // Vérifier si les 6 LEDs sont allumées pendant plus de 3 secondes
 if (ledsState[0] && ledsState[1] && ledsState[2] && ledsState[3] && ledsState[4] && ledsState[5]) {
 win = true; // Si les LEDs sont allumées, on démarre le timer
 victoire();
 }
}
void blinkAllLeds(int times) {
 for (int i = 0; i < times; i++) {
 for (int j = 0; j < numLed; j++) {
 digitalWrite(ledPins[j], HIGH); // Allume toutes les LEDs
 }
 delay(500); // Attendre un peu
 for (int j = 0; j < numLed; j++) {
 digitalWrite(ledPins[j], LOW); // Éteindre toutes les LEDs
 }
 delay(500); // Attendre encore
 }
}

void resetLeds() {
 // Éteindre toutes les LEDs
 for (int i = 0; i < numLed; i++) {
 digitalWrite(ledPins[i], LOW);
 }
 delay(500); // Attendre un peu avant de recommencer
}