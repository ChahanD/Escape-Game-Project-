#include <Keypad.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include <PubSubClient.h>

const byte LIGNES = 4; // 4 L
const byte COLONNES = 3; // 3 C

// correspondance touches clavier matriciel
char keys[LIGNES][COLONNES] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};

// config les pins pour L et C
byte lignesPins[LIGNES] = {4, 5, 6, 7}; // GPIO L
byte colonnesPins[COLONNES] = {20, 19, 16}; // GPIO C

// init le clavier pour avoir liens entre C et L ==> donne numéro 
Keypad keypad = Keypad(makeKeymap(keys), lignesPins, colonnesPins, LIGNES, COLONNES);

const String SECRET_CODE = "2012"; // code définit
const String FERMER_CODE = "0000"; // code pour fermer le coffre 
String enteredCode = "";           // stockage données du user 

// init servo
Servo servo;
bool coffreOuvert = false; // au début, coffre fermé

// init LEDs
const int LED_VERTE = 22;
const int LED_ROUGE = 21;

// Informations WiFi
const char* ssid = "CPE@IDIoTsLab";
const char* password = "Rob4student";

// Broker MQTT
const char* mqtt_server = "192.168.1.227";
const int mqtt_port = 1883; // Port du broker MQTT

const char* mqtt_username = "escape";
const char* mqtt_password = "game";

// Création des objets WiFi et MQTT
WiFiClient espClient;
PubSubClient client(espClient);

// Fonction pour configurer le WiFi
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

// Fonction pour reconnecter au broker MQTT
void reconnect() {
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

// Fonction de publication du message MQTT
void publishMessage(String message) {
  if (client.publish("escape_game/challenges", message.c_str())) {
    Serial.println("Message envoyé avec succès");
  } else {
    Serial.println("Erreur d'envoi du message");
  }
}

void setup() {
  Serial.begin(115200); // init comm série
  Serial.println("Entrez le code secret pour ouvrir le coffre.");

  // Initialisation des LEDs
  pinMode(LED_VERTE, OUTPUT);
  pinMode(LED_ROUGE, OUTPUT);
  digitalWrite(LED_VERTE, LOW); // Éteindre les LEDs au début
  digitalWrite(LED_ROUGE, LOW);

  servo.attach(23); // servo à gpio 23
  servo.write(90);  // pos init (coffre fermé)

  // Initialisation WiFi et MQTT
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  // Vérifie si le client MQTT est toujours connecté, sinon reconnecte
  if (!client.connected()) {
    reconnect();
  }
  client.loop(); // Gère la communication avec le broker MQTT

  char key = keypad.getKey(); // lecture de la touche à instant t

  if (key) {
    // affiche touche sur term
    Serial.print("Touche pressée : ");
    Serial.println(key);

    // verif si la touche est valide ou non
    if (key >= '0' && key <= '9') {
      enteredCode += key; // Ajouter la touche au code saisi
      Serial.print("Code actuel : ");
      Serial.println(enteredCode);

    } else if (key == '#') {
      // si '#' pressé, valider code

      if (coffreOuvert) { // si coffre ouvert, vérif le code pour le fermer
        if (enteredCode == FERMER_CODE) {
          Serial.println("Code correct ! Coffre fermé !");
          fermezCoffre(); // ferme le coffre
          allumerLed(LED_VERTE); // Allume la LED verte
          publishMessage("challenge_ferme"); // Publie un message de fermeture
        } else {
          Serial.println("Code incorrect. Impossible de fermer le coffre.");
          allumerLed(LED_ROUGE); // Allume la LED rouge
        }

      } else { // si coffre fermé, vérif le code pour l'ouvrir
        if (enteredCode == SECRET_CODE) {
          Serial.println("Code correct ! Coffre ouvert !");
          ouvrirCoffre(); // ouvre le coffre
          allumerLed(LED_VERTE); // Allume la LED verte
          publishMessage("challenge_10"); // Publie un message de réussite
        } else {
          Serial.println("Code incorrect. Réessayez.");
          allumerLed(LED_ROUGE); // Allume la LED rouge
        }
      }
      // réinit le code saisi après validation
      enteredCode = "";

    } else if (key == '*') {
      // si '*' pressé, réinit le code saisi
      Serial.println("Recommencez.");
      enteredCode = "";
    }

    // limite code à 4 chiffres max 
    if (enteredCode.length() > 4) {
      Serial.println("4 chiffres maximum ! Recommencez.");
      enteredCode = "";
    }
  }
}

// fonction pour servo / ouvrir le coffre 
void ouvrirCoffre() {
  servo.write(0);  
  coffreOuvert = true;
  Serial.println("Coffre ouvert.");
}

// fonction pour fermer coffre
void fermezCoffre() {
  servo.write(90);   
  coffreOuvert = false;
  Serial.println("Coffre fermé.");
}

// fonction pour allumer une LED
void allumerLed(int led) {
  digitalWrite(LED_VERTE, LOW); // Éteindre les LEDs avant d'allumer une autre
  digitalWrite(LED_ROUGE, LOW);
  digitalWrite(led, HIGH); // Allume la LED spécifiée
}
