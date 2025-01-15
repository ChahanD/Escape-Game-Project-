#include <TFT_eSPI.h>  // Bibliothèque pour l'écran ST7789

TFT_eSPI tft = TFT_eSPI();

// GPIO des câbles importants
const int cableRouge = 17;  
const int cableVert = 25;   
const int cableBleu = 38;   

// variables pour suivre les états des câbles
bool rougeOK = false;
bool vertOK = false;
bool bleuOK = false;

void setup() {
  // init des GPIO comme entrées avec résistances pull-up
  pinMode(cableRouge, INPUT_PULLUP);
  pinMode(cableVert, INPUT_PULLUP);
  pinMode(cableBleu, INPUT_PULLUP);

  // init de l'écran T-Display
  tft.init();
  tft.setRotation(0);  // orientation paysage
  tft.fillScreen(TFT_BLACK);  // effacer l'écran

  // config l'affichage
  tft.setTextDatum(MC_DATUM);  // centre de l'écran
  tft.setTextColor(TFT_WHITE, TFT_BLACK);  // texte blanc sur fond noir

  // message d'attente
  afficherMessage("Branchez", "les cables");
}

void loop() {
  // lecture états des câbles
  rougeOK = digitalRead(cableRouge) == LOW;  // câble branché
  vertOK = digitalRead(cableVert) == LOW;   
  bleuOK = digitalRead(cableBleu) == LOW;  

  // si tous les câbles sont branchés correctement
  if (rougeOK && vertOK && bleuOK) {
    afficherMessage("Poids :", "5 kg");
  } else {
    afficherMessage("Branchez ", "les cables");
  }

  delay(1000);  
}

// fonction pour afficher un message sur l'écran T-Display 
void afficherMessage(String ligne1, String ligne2) {
  tft.fillScreen(TFT_BLACK);  // effacer l'écran avant d'afficher le texte
  tft.setTextSize(2);  // ajuster la taille pour une bonne lisibilité

  int decalageX = 15;  // décalage vers la droite en pixels

  // afficher la première ligne
  tft.drawString(ligne1, (tft.width() / 2) + decalageX, tft.height() / 2 - 25);

  // Afficher la deuxième ligne
  tft.drawString(ligne2, (tft.width() / 2) + decalageX, tft.height() / 2 + 5);
}
