#include <WiFi.h>
#include <PubSubClient.h>


const int ledPins[] = {16,19,21,7,22,20};
const int numLed = 6;
const int pinVolt = 4;

bool win = false; // Variable pour vérifier l'état des LEDs


// Remplissez avec vos informations réseau
const char* ssid = "CPE@IDIoTsLab"; // Nom de votre réseau Wi-Fi
const char* password = "Rob4student"; // Mot de passe Wi-Fi

// Broker MQTT (ici avec un broker local, mais vous pouvez utiliser des brokers publics comme test.mosquitto.org)
const char* mqtt_server = "192.168.1.120"; // Exemple : "test.mosquitto.org"
const int mqtt_port = 1883; // Port du broker MQTT (par défaut 1883)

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




void loop(){
 float Voltage = analogRead(pinVolt);

 Serial.println("tension");
 Serial.print(Voltage);

 // Vérifie si le client MQTT est toujours connecté, sinon reconnecte
 if (!client.connected()) {
 reconnect();
 }
 client.loop(); // Gère la communication avec le broker MQTT

 
 manageLeds(Voltage);
 delay(1000);
}


void victoire(){ 
 // Si les 6 LEDs restent allumées pendant plus de 3 secondes, afficher "gagner"
 if (win) {
 //Serial.println("Gagner");
 publishMessage();
 blinkAllLeds(3); // Clignote 3 fois toutes les LEDs
 delay(3000); // Attendre que "gagner" soit lu
 resetLeds(); // Réinitialiser les LEDs
 }

}

void manageLeds(float Voltage) {
 // Gérer l'état des LEDs en fonction de la tension lue
 bool ledsState[numLed] = {false, false, false, false, false, false}; // Tableau pour suivre l'état des LEDs
 
 if (Voltage >= 113) ledsState[0] = true;
 if (Voltage >= 320) ledsState[1] = true;
 if (Voltage >= 430) ledsState[2] = true;
 if (Voltage >= 620) ledsState[3] = true;
 if (Voltage >= 833) ledsState[4] = true;
 if (Voltage >= 1024) ledsState[5] = true;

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
