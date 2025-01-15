#include <Arduino.h>

#define FIL_METAL_GPIO 4     // GPIO pour le fil métallique
#define HAUT_PARLEUR_GPIO 16 // GPIO pour le haut-parleur

void setup() {
  pinMode(FIL_METAL_GPIO, INPUT_PULLUP); // Détection du contact
  pinMode(HAUT_PARLEUR_GPIO, OUTPUT);    // Contrôle du haut-parleur

  Serial.begin(115200);
  Serial.println("Fil rouge prêt !");
}

void loop() {
  if (digitalRead(FIL_METAL_GPIO) == LOW) { // Collision détectée
    Serial.println("Collision détectée !");
    tone(HAUT_PARLEUR_GPIO, 1000, 100); // Jouer un son à 1000 Hz pendant 100 ms
    delay(500); // Attente pour éviter la répétition
  }
}
