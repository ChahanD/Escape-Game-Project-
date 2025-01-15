#include <Keypad.h>
#include <ESP32Servo.h>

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
const String FERMER_CODE = "0000"; // code pour fermer le code 
String enteredCode = "";           // stockage données du user 

// init servo
Servo servo;
bool coffreOuvert = false; // au début, coffre fermé

void setup() {
  Serial.begin(115200); // init comm série
  Serial.println("Entrez le code secret pour ouvrir le coffre.");

  servo.attach(23); // servo à gpio 23
  servo.write(0);  // pos init
}

void loop() {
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
        } else {
          Serial.println("Code incorrect. Impossible de fermer le coffre.");
        }

      } else { // si coffre fermé, vérif le code pour l'ouvrir
        if (enteredCode == SECRET_CODE) {
          Serial.println("Code correct ! Coffre ouvert !");
          ouvrirCoffre(); // ouvre le coffre
        } else {
          Serial.println("Code incorrect. Réessayez.");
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
