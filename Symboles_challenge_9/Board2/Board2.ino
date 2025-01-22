#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>
#include <VL53L0X.h>
#include <TFT_eSPI.h>
#include <SPI.h>
#include <PubSubClient.h>  


// Inclure les fichiers des 20 logos
#include "data/logo1.h"
#include "data/logo2.h"
#include "data/logo3.h"
#include "data/logo4.h"
#include "data/logo5.h"
#include "data/logo6.h"
#include "data/logo7.h"
#include "data/logo8.h"
#include "data/logo9.h"
#include "data/logo10.h"
#include "data/logo11.h"
#include "data/logo12.h"
#include "data/logo13.h"
#include "data/logo14.h"
#include "data/logo15.h"
#include "data/logo16.h"
#include "data/logo17.h"
#include "data/logo18.h"
#include "data/logo19.h"
#include "data/logo20.h"

// Informations WiFi salle robotique
const char* ssid = "CPE@IDIoTsLab";
const char* password = "Rob4student";

// Broker MQTT
const char* mqtt_server = "192.168.1.227"; // IP de l'esp32 serveur
const int mqtt_port = 1883; // Port du broker MQTT

// Protection de la connexion par id et mdp
const char* mqtt_username = "escape";
const char* mqtt_password = "game";

// Création des objets WiFi et MQTT
WiFiClient espClient;
PubSubClient client(espClient);

bool gameStarted = false;

TFT_eSPI tft = TFT_eSPI();

// Résolution de l'écran
const int SCREEN_WIDTH = 135;
const int SCREEN_HEIGHT = 240;

// Structure pour stocker les informations des logos
struct Logo {
  const unsigned short* data; // Données de l'image
  int width;                  // Largeur de l'image
  int height;                 // Hauteur de l'image
};

// Tableau des logos et leurs dimensions
Logo logos[20] = {
    {logo1, logo1_WIDTH, logo1_HEIGHT}, {logo2, logo2_WIDTH, logo2_HEIGHT}, 
    {logo3, logo3_WIDTH, logo3_HEIGHT}, {logo4, logo4_WIDTH, logo4_HEIGHT}, 
    {logo5, logo5_WIDTH, logo5_HEIGHT}, {logo6, logo6_WIDTH, logo6_HEIGHT}, 
    {logo7, logo7_WIDTH, logo7_HEIGHT}, {logo8, logo8_WIDTH, logo8_HEIGHT}, 
    {logo9, logo9_WIDTH, logo9_HEIGHT}, {logo10, logo10_WIDTH, logo10_HEIGHT},
    {logo11, logo11_WIDTH, logo11_HEIGHT}, {logo12, logo12_WIDTH, logo12_HEIGHT},
    {logo13, logo13_WIDTH, logo13_HEIGHT}, {logo14, logo14_WIDTH, logo14_HEIGHT},
    {logo15, logo15_WIDTH, logo15_HEIGHT}, {logo16, logo16_WIDTH, logo16_HEIGHT},
    {logo17, logo17_WIDTH, logo17_HEIGHT}, {logo18, logo18_WIDTH, logo18_HEIGHT},
    {logo19, logo19_WIDTH, logo19_HEIGHT}, {logo20, logo20_WIDTH, logo20_HEIGHT}
};

// Variables globales pour un logo et une position spécifiés
int specifiedLogoIndex = -1; // Index du logo (par défaut aucun logo spécifié)
int specifiedPosition = -1;  // Position (par défaut aucune position spécifiée)

// Tableau pour garder une trace des logos affichés précédemment
int previousLogos[4] = {-1, -1, -1, -1};

// Fonction pour définir dynamiquement un logo et une position
void setSpecifiedLogoAndPosition(int logoIndex, int position) {
  specifiedLogoIndex = logoIndex; // Index du logo (0 à 19)
  specifiedPosition = position;   // Position (1 à 4)
}

// Fonction pour générer un cycle de 4 images avec inversion des positions
void generateCustomCycle() {
  int selectedLogos[4];
  bool usedPositions[4] = {false, false, false, false};

  // Vérifier si un logo et une position sont spécifiés
  if (specifiedLogoIndex != -1 && specifiedPosition != -1) {
    // Placer le logo spécifié dans la position inversée
    selectedLogos[4 - specifiedPosition] = specifiedLogoIndex;
    usedPositions[4 - specifiedPosition] = true;
  }

  // Remplir les autres positions avec des logos aléatoires
  for (int i = 0; i < 4; i++) {
    if (usedPositions[i]) continue; // Position déjà occupée

    bool unique;
    do {
      unique = true;
      int randomLogo = random(0, 20);

      // Vérifier l'unicité
      for (int j = 0; j < i; j++) {
        if (selectedLogos[j] == randomLogo) {
          unique = false;
          break;
        }
      }

      // Vérifier que ce n'est pas le logo spécifié
      if (randomLogo == specifiedLogoIndex) {
        unique = false;
      }

      if (unique) {
        selectedLogos[i] = randomLogo;
      }
    } while (!unique);
  }

  // Afficher les logos
  int currentY = SCREEN_HEIGHT; // Partir du bas de l'écran
  tft.fillScreen(TFT_BLACK);    // Effacer l'écran avant d'afficher les nouvelles images
  for (int i = 0; i < 4; i++) {
    Logo selectedLogo = logos[selectedLogos[3 - i]]; // Inverser l'ordre pour partir du bas

    // Calcul pour centrer horizontalement
    int centeredX = (SCREEN_WIDTH - selectedLogo.width) / 2;

    // Afficher l'image
    currentY -= selectedLogo.height; // Descendre avant d'afficher
    tft.pushImage(centeredX, currentY, selectedLogo.width, selectedLogo.height, selectedLogo.data);

    // Mise à jour de la position verticale
    currentY -= 5; // Ajouter un espacement de 5 pixels
  }
}

// f0:08:d1:c8:80:24
uint8_t broadcastAddress[] = {0xF0, 0x08, 0xD1, 0xC8, 0x80, 0x24};

String success;
int positionnumb;
int logonumb;
int switchmain=1;
int counter=0;
int but1 = 2;
int but2 = 17;
int but3 = 22;
int but4 = 21;
bool boolloop=true;
bool debut=true;
bool messagerecu=true;
int nombcycles=0;

typedef struct struct_message {
    int pos;
    int logo;
    int switchmain;
    int cycles;
} struct_message;

struct_message incom;
struct_message send;

esp_now_peer_info_t peerInfo;

// Callback when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {

}

void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&incom, incomingData, sizeof(incom));
  Serial.print("Bytes received: ");
  switchmain = incom.switchmain;
  positionnumb = incom.pos;
  logonumb = incom.logo;
  boolloop=true;
  messagerecu=true;
  nombcycles=incom.cycles;
  Serial.println(nombcycles);
  if(nombcycles==5){
  victoire2();
  }
  
}

void setup() {
    // Ajouter
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(mqttCallback); // Set the callback function for incoming messages

  pinMode(but1,INPUT);
  pinMode(but2,INPUT);
  pinMode(but3,INPUT);
  pinMode(but4,INPUT);
  tft.init();
  tft.fillScreen(TFT_BLACK);
  tft.setRotation(0);
  randomSeed(analogRead(0));
  // Init Serial Monitor
  Serial.begin(115200);
 
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Once ESPNow is successfully Init, we will register for Send CB to
  // get the status of Trasnmitted packet
  esp_now_register_send_cb(OnDataSent);
  
  // Register peer
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  // Add peer        
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }
  // Register for a callback function that will be called when data is received
  esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv));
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
  if (String(topic) == "escape_game/challenges" && message == "go_ecran_1") {
    gameStarted = true; // Start the game when "go_challenge_fil" is received
    Serial.println("Game started: go_ecran_1 received");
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
  if (nombcycles==5){publishMessage("AAAAAAAAAAAAAAAAA");delay(1000);switchmain = 2;victoire();}
  if (!client.connected()) {
  reconnect();
  }
  client.loop();

  if (gameStarted) {
  delay(1000);
  while(messagerecu==false){};
  messagerecu==false;
  if (switchmain==1){
    answering();
    boolloop=true;
  }
  else if(switchmain==2){
    if(boolloop){
    setSpecifiedLogoAndPosition(logonumb, positionnumb);
    generateCustomCycle();
    boolloop=false;
    }
  }
}
}


void displaySingleLogoCentered(int logoIndex) {
  // VÃ©rification de l'indice du logo
  if (logoIndex < 0 || logoIndex >= 20) {
    Serial.println("Indice du logo invalide !");
    return;
  }

  // Effacer l'Ã©cran
  tft.fillScreen(TFT_BLACK);

  // RÃ©cupÃ©rer le logo spÃ©cifiÃ©
  Logo logoToDisplay = logos[logoIndex];

  // Calcul des coordonnÃ©es pour centrer l'image entre les positions 2 et 3
  int centeredX = (SCREEN_WIDTH - logoToDisplay.width) / 2;
  int centeredY = (SCREEN_HEIGHT / 2) - (logoToDisplay.height / 2);

  // Afficher l'image
  tft.pushImage(centeredX, centeredY, logoToDisplay.width, logoToDisplay.height, logoToDisplay.data);
}


void answering(){
  int choicelogo=random(0,20);
  int choicepos=random(1,5);
  send.logo=choicelogo;
  send.pos=choicepos;
  send.switchmain=2;
  send.cycles=nombcycles;
  counter=0;
    // Send message via ESP-NOW
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &send, sizeof(send));
   
  if (result == ESP_OK) {
    Serial.println("Sent with success");
  }
  else {
    Serial.println("Error sending the data");
  }
  while(true){
    displaySingleLogoCentered(choicelogo);
    if (digitalRead(but1)==HIGH){
      delay(100);
      if(choicepos==1){
        send.switchmain=1;
        nombcycles=nombcycles+1;
        send.cycles=nombcycles;
        esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &send, sizeof(send));
        victoire();
        while (result != ESP_OK) {};
        counter=60;
      }
      else{
        defaite();
        counter=60;
      }
    }
    if (digitalRead(but2)==HIGH){
      delay(100);
      if(choicepos==2){
        send.switchmain=1;
        nombcycles=nombcycles+1;
        send.cycles=nombcycles;
        esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &send, sizeof(send));
        victoire();
        while (result != ESP_OK) {};
        counter=60;
      }
      else{
        defaite();
        counter=60;
      }
    }
    if (digitalRead(but3)==HIGH){
      delay(100);
      if(choicepos==3){
        send.switchmain=1;
        nombcycles=nombcycles+1;
        send.cycles=nombcycles;
        esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &send, sizeof(send));
        victoire();
      while (result != ESP_OK) {};
        counter=60;
      }
      else{
        defaite();
        counter=60;
      }
    }
    if (digitalRead(but4)==HIGH){
      delay(100);
      if(choicepos==4){
        send.switchmain=1;
        nombcycles=nombcycles+1;
        send.cycles=nombcycles;
        esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &send, sizeof(send));
        victoire();
        while (result != ESP_OK) {};
        counter=60;
      }
      else{
        defaite();
        counter=60;
      }
    }
      if (counter==60){
          tft.fillScreen(TFT_BLACK);
          break;
        }
      counter=counter+1;
      delay(1000);
    }
    Serial.print("Compte a rebours terminé");
  }

  void victoire(){
    while(true){
    tft.fillScreen(TFT_GREEN);
    delay(500);
    tft.fillScreen(TFT_BLACK);
    delay(500);
    tft.fillScreen(TFT_GREEN);
    delay(500);
    tft.fillScreen(TFT_BLACK);
    delay(500);
    tft.fillScreen(TFT_GREEN);
    delay(500);
    if(nombcycles<5){
      break;
    }
    }
  }

  void defaite(){
    nombcycles=0;
    tft.fillScreen(TFT_RED);
    delay(500);
    tft.fillScreen(TFT_BLACK);
    delay(500);
    tft.fillScreen(TFT_RED);
    delay(500);
    tft.fillScreen(TFT_BLACK);
    delay(500);
    tft.fillScreen(TFT_RED);
    delay(500);
  }


  void victoire2(){
    publishMessage("challenge_9");
  }