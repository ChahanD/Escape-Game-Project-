# **README - Épreuve Fil métalique**

## **Introduction**
Le jeu du crochet avec fil métallique est un jeu d'adresse où l'objectif est de faire passer un crochet le long d'un fil métallique sans le toucher. 

## **Principe du jeu**
Un fil métallique est fixé sur un support formant un parcours. Le joueur tient un crochet relié à une poignée. L'objectif est de déplacer cet anneau du début à la fin du fil sans le toucher.
Si l'anneau touche le fil métallique, un contact est détecté, ce qui déclenche un son et le joueur perds 10 secondes.
Le joueur gagne s'il arrive au bout du parcours.

## **Matériel utilisé**
- Fil métallique : Forme le parcours du jeu.
- ESP32 Beetle-C6 : Microcontrôleur responsable du traitement des signaux et de la communication avec le serveur.
- Résistance de 470 ohms : Limite le courant entrant dans la base du transistor.
- Transistor NPN (2222A) : Permet de contrôler le beeper avec un faible signal de l'ESP32.
- Beeper actif : Émet un son lorsque le crochet touche le fil.
- Cadenas : Sert à empêcher les joueurs de jouer avant d'avoir validé le jeu précédent.

## **Technologies utilisées**
1. ESP32 Beetle-C6 \
Réagit au contact entre le fil métallique et l'anneau.
Active le beeper via un signal GPIO en cas de détection de contact.
2. Transistor NPN et Résistance \
Le beeper actif nécessite une alimentation de 5V, mais les GPIO de l'ESP32 ne délivrent qu’environ 3.3V.
Solution :
Le Vin de l'ESP32 fournit les 5V nécessaires au beeper.
Un transistor NPN (2222A) est utilisé comme interrupteur pour activer ou désactiver le beeper.
Une résistance de 470 Ω est placée en série avec la base du transistor pour limiter le courant d'entrée.
3. Communication MQTT \
Permet à l'ESP32 de publier des messages pour signaler :
Les contacts détectés entre le crochet et le fil.
Le succès du joueur lorsqu'il atteint la fin du parcours (contact entre le crochet et l'anneau final).
Exemple de messages envoyés :
"fail_0:10" en cas de pénalité.
"challenge_7" si le parcours est terminé.


2. **Communication MQTT :**
   - Publication des messages de succès ou d’échec.
   - Permet l’interaction avec le serveur de l’épreuve.

## **Fonctionnement du Code**

<img src="algo_fil.jpg" width="300">

## **Schéma de Connexion :**

<img src="algo_fil.jpg" width="300">
