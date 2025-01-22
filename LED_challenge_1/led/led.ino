#include <WiFi.h>
#include <PubSubClient.h>

int led1 = 23;
int led2 = 22;
int led3 = 21;
int led4 = 7;
int but1 = 16;
int but2 = 19;
int but3 = 20;
int but4 = 6;
int counter=0;
int randomansw[8];
int answer[8];
int numbcycle=1;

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
  randomSeed(analogRead(0));
  randomansw[0]=random(1,5);
  randomansw[1]=random(1,5);
  randomansw[2]=random(1,5);
  randomansw[3]=random(1,5);
  pinMode(led1,OUTPUT);
  pinMode(led2,OUTPUT);
  pinMode(led3,OUTPUT);
  pinMode(led4,OUTPUT);
  pinMode(but1,INPUT);
  pinMode(but2,INPUT);
  pinMode(but3,INPUT);
  pinMode(but4,INPUT);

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
void publishMessage(String message) {
 if (client.publish("escape_game/challenges", message.c_str())) {
 } else {
 }
}

void loop() {
  // Vérifie si le client MQTT est toujours connecté, sinon reconnecte
 if (!client.connected()) {
 reconnect();
 }
 client.loop(); // Gère la communication avec le broker MQTT

  digitalWrite(led1,LOW);
  digitalWrite(led2,LOW);
  digitalWrite(led3,LOW);
  digitalWrite(led4,LOW);
  if (digitalRead(but1)==HIGH){
    answering();
  }
  if (digitalRead(but2)==HIGH){
    answering();
  }
  if (digitalRead(but3)==HIGH){
    answering();
  }
  if (digitalRead(but4)==HIGH){
    answering();
  }
  else{
    if (counter==50){
      cycle();
      counter=0;
    }
    counter=counter+1;
    delay(100);
  }
}

void answering(){
  int counteransw=0;
  while(true){
      if (digitalRead(but1)==HIGH){
      digitalWrite(led1,HIGH);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      delay(500);
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      counter=0;
      answer[counteransw]=1;
      counteransw=counteransw+1;
    }
    if (digitalRead(but2)==HIGH){
      digitalWrite(led1,LOW);
      digitalWrite(led2,HIGH);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      delay(500);
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      counter=0;
      answer[counteransw]=2;
      counteransw=counteransw+1;
    }
    if (digitalRead(but3)==HIGH){
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,HIGH);
      digitalWrite(led4,LOW);
      delay(500);
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      counter=0;
      answer[counteransw]=3;
      counteransw=counteransw+1;
    }
    if (digitalRead(but4)==HIGH){
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,HIGH);
      delay(500);
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      counter=0;
      answer[counteransw]=4;
      counteransw=counteransw+1;
    }
    else{
      if (counter==10){
        if (verif()){
          numbcycle=numbcycle+1;
          victoire();
          newcycle();
          break;
        }
        else{
          defeat();
          break;                                                                    
        }
      }
      counter=counter+1;
      delay(100);
    }
  }
}

bool verif(){
  bool goodansw=true;
  int len;
  switch(numbcycle){
    case 1:
      len=3;
      break;
    case 2:
      len=5;
      break;
    case 3:
      len=7;
      break;   
  }
  for (int i=0; i<=len;i++){
    if (randomansw[i] != answer[i]){
      goodansw=false;
    }
  }
  return goodansw;  

}

void victoire() {
  bool fini=true;
  bool messageSent = false; 
  while(fini){
    for (int i=0; i<=3;i++){
      digitalWrite(led1,HIGH);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      delay(100);
      digitalWrite(led1,LOW);
      digitalWrite(led2,HIGH);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      delay(100);
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,HIGH);
      digitalWrite(led4,LOW);
      delay(100);
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,HIGH);
      delay(100);
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,HIGH);
      delay(100);
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,HIGH);
      digitalWrite(led4,LOW);
      delay(100);
      digitalWrite(led1,LOW);
      digitalWrite(led2,HIGH);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      delay(100);
      digitalWrite(led1,HIGH);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      delay(100);
      if(numbcycle!=4){
        fini=false;
      }
      else {
        if (!messageSent) {
          publishMessage("challenge_1");
          messageSent = true; // Marque le message comme envoyé
        }
        }
    }
  }
}

void newcycle(){
  int len;
  switch(numbcycle){
    case 1:
      len=3;
      break;
    case 2:
      len=5;
      break;
    case 3:
      len=7;
      break;   
  }
  for (int i=0; i<=len;i++){
      randomansw[i]=random(1,5);
  }

}

void defeat(){
  digitalWrite(led1,HIGH);
  digitalWrite(led2,HIGH);
  digitalWrite(led3,HIGH);
  digitalWrite(led4,HIGH);
  delay(1000);
  digitalWrite(led1,LOW);
  digitalWrite(led2,LOW);
  digitalWrite(led3,LOW);
  digitalWrite(led4,LOW);
  delay(500);
  digitalWrite(led1,HIGH);
  digitalWrite(led2,HIGH);
  digitalWrite(led3,HIGH);
  digitalWrite(led4,HIGH);
  delay(1000);
  digitalWrite(led1,LOW);
  digitalWrite(led2,LOW);
  digitalWrite(led3,LOW);
  digitalWrite(led4,LOW);
  delay(500);
  numbcycle=1;
  newcycle();
}

void cycle(){
  int delaytime=500;
  int len;
  switch(numbcycle){
    case 1:
      len=3;
      break;
    case 2:
      len=5;
      break;
    case 3:
      len=7;
      break;   
  }
  for (int i=0; i<=len;i++){
    if (randomansw[i]==1){
      digitalWrite(led1,HIGH);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      delay(delaytime);
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      delay(delaytime/2);
    }
    if (randomansw[i]==2){
      digitalWrite(led1,LOW);
      digitalWrite(led2,HIGH);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      delay(delaytime);
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      delay(delaytime/2);
    }
    if (randomansw[i]==3){
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,HIGH);
      digitalWrite(led4,LOW);
      delay(delaytime);
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      delay(delaytime/2);
    }
    if (randomansw[i]==4){
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,HIGH);
      delay(delaytime);
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      delay(delaytime/2);
    }
  }
}