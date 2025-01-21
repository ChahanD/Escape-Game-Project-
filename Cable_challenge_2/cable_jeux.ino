#include <TFT_eSPI.h>  // bib pour l'écran
#include <WiFi.h>
#include <PubSubClient.h>

// === Écran TFT ===
TFT_eSPI tft = TFT_eSPI();

// GPIO câbles importants
const int cableRouge = 17;  
const int cableVert = 25;   
const int cableBleu = 38;   

// === WiFi et MQTT ===
// Informations WiFi
const char* ssid = "CPE@IDIoTsLab";
const char* password = "Rob4student";

// Broker MQTT
const char* mqtt_server = "192.168.1.227";
const int mqtt_port = 1883;

const char* mqtt_username = "escape";
const char* mqtt_password = "game";

// Création des objets WiFi et MQTT
WiFiClient espClient;
PubSubClient client(espClient);

// variables pour suivre les états des câbles
bool rougeOK = false;
bool vertOK = false;
bool bleuOK = false;
bool allCablesConnected = false;  // indique si tous les câbles sont connectés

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

void reconnect() {
  // reconnexion MQTT
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    if (client.connect("ESP32Client", mqtt_username, mqtt_password)) {
      Serial.println("connected");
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

// === Setup ===
void setup() {
  Serial.begin(115200);

  // init des GPIO comme entrées avec résistances pull-up
  pinMode(cableRouge, INPUT_PULLUP);
  pinMode(cableVert, INPUT_PULLUP);
  pinMode(cableBleu, INPUT_PULLUP);

  // init de l'écran T-Display
  tft.init();
  tft.setRotation(3);  // orientation paysage (port USB vers la gauche)
  tft.fillScreen(TFT_BLACK);  

  // config l'affichage
  tft.setTextDatum(MC_DATUM);  // centre de l'écran
  tft.setTextColor(TFT_WHITE, TFT_BLACK);  // texte blanc sur fond noir
  afficherMessage("Branchez", "les cables");

  // init du WiFi et MQTT
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

// === Fonction d'affichage de messages sur l'écran TFT ===
void afficherMessage(String ligne1, String ligne2) {
  tft.fillScreen(TFT_BLACK);  
  tft.setTextSize(2);  // ajuster la taille pour une bonne lisibilité

  int decalageX = 15;  // décalage vers la droite en pixels

  // afficher la première ligne
  tft.drawString(ligne1, (tft.width() / 2) + decalageX, tft.height() / 2 - 25);

  // afficher la deuxième ligne
  tft.drawString(ligne2, (tft.width() / 2) + decalageX, tft.height() / 2 + 5);
}

// === Boucle Principale ===
void loop() {
  // vérifie si le client MQTT est toujours connecté, sinon reco
  if (!client.connected()) {
    reconnect();
  }
  client.loop(); // gère la communication avec le broker MQTT

  // Lire les états des câbles
  rougeOK = digitalRead(cableRouge) == LOW;  // cables connectés si LOW
  vertOK = digitalRead(cableVert) == LOW;   
  bleuOK = digitalRead(cableBleu) == LOW;   

  // vérifie si tous les câbles sont branchés
  if (rougeOK && vertOK && bleuOK) {
    if (!allCablesConnected) {  // si les câbles viennent juste d'être connectés
      afficherMessage("Poids :", "32 g");
      publishMessage("challenge_2"); // publie le message de succès
      allCablesConnected = true;  // marque les câbles comme connectés
    }
  } else {
    if (allCablesConnected) {  // si les câbles viennent d'être débranchés
      afficherMessage("Branchez", "les cables");
      allCablesConnected = false;  // marque les câbles comme déconnectés
    }
  }

  delay(100);  
}