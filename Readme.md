# Escape Game - Projet Majeur

## Introduction

Dans ce projet de majeure, nous avons conçu et réalisé un escape game intégrant des épreuves basées sur la robotique et l'électronique interactive. L'objectif était de créer une expérience immersive où les joueurs, confrontés à des défis variés, doivent résoudre des énigmes technologiques pour progresser dans le jeu.

Pour atteindre cet objectif, nous avons utilisé un large éventail de matériels, notamment le robot humanoïde Pepper, divers capteurs (poids, infrarouge, etc.), des actionneurs, des cartes électroniques, des moteurs, des LEDs, ainsi que des pièces imprimées en 3D. Ces éléments ont permis de rendre chaque épreuve unique et engageante.

Côté logiciel, nous avons exploité des technologies avancées comme MQTT pour la communication en réseau, le traitement d'image à l'aide de Python et OpenCV pour des épreuves de vision, ainsi que la programmation embarquée via Arduino IDE pour piloter des composants électroniques. Cette intégration de matériel et de logiciel a permis de créer un environnement interactif et immersif pour les joueurs.

Voici les supports disponibles sur ce projet :
 - [Pitch vidéo de l'escape game](https://youtu.be/09Q3UKofZAY)
 - [Installation de l'escape game](https://youtu.be/sv5BqVjxGpg)
 - [Présentation du projet](https://gitlab.com/cpelyon/rob/5eti-2024-2025/projet/Sujet_1_EscapeGame/S1_G1_Linnel_Castanier_Esmilaire_Donikian_Reche_Ludwig/-/blob/main/Escape_Game.pdf)


## Table des matières

- [Introduction](#introduction)
- [Table des matières](#table-des-matières)
- [Épreuves](#épreuves)
  - [Jeu de LED](#jeu-de-led)
  - [Câbles de couleur](#câbles-de-couleur)
  - [Capteur poids](#capteur-poids)
  - [Bras Scara](#bras-scara)
  - [Labyrinthe](#labyrinthe)
  - [Pepper](#pepper)
  - [Hélice](#hélice)
  - [Fil métallique](#fil-métallique)
  - [Vision](#vision)
  - [Ecrans symboles](#écrans-symboles)
  - [Coffre](#coffre)
- [Interface](#interface)
  - [Serveur Mqqt](#serveur-mqqt)
- [Univers](#univers)
  - [*Thème : "Le Laboratoire du Futur : Réactiver Nova"*](#thème--le-laboratoire-du-futur--réactiver-nova)
  - [*Contexte :*](#contexte)
  - [*Épreuve 1 : "Jeu de LED"*](#épreuve-1--jeu-de-led)
  - [*Épreuve 2 : "Câbles colorés"*](#épreuve-2--câbles-colorés)
  - [*Épreuve 3 : "Capteur de poids"*](#épreuve-3--capteur-de-poids)
  - [*Épreuve 4 : "Labyrinthe"*](#épreuve-4--labyrinthe)
  - [*Épreuve 5 : "Pepper"*](#épreuve-5--pepper)
  - [*Épreuve 6 : "Hélice"*](#épreuve-6--hélice)
  - [*Épreuve 7 : "Fil métallique"*](#épreuve-7--fil-métallique)
  - [*Épreuve 8 : "Vision"*](#épreuve-8--vision)
  - [*Épreuve 9 : "Ecran symbole"*](#épreuve-9--écran-symbole)
  - [*Épreuve 10 : "Coffre"*](#épreuve-10--coffre)
  - [Solutions](#solutions)
- [Conclusion](#conclusion)

## Épreuves

Ci-dessous vous trouverez l'enchaînement des épreuves : 

<img src="data_readme/epreuves.png" width="600">


### Jeu de LED

**Entrée** : Cette épreuve ne nécessite pas d'indices ou de matériel \
**Sortie** : L'interface affiche des instructions pour l'épreuve des câbles de couleur

**Materiel** :
 - 4 LED de couleurs
 - 4 boutons
 - Un esp32 beetle-C6
 - Un boîtier imprimé en 3D
 -Des résistances adaptées pour chaque couleurs ~200 ohm (Tout juste)

**Photos** :

<img src="data_readme/LED.jpg" width="300">
<img src="data_readme/algo_LED.png" width="300">

------------------------------------

### Câbles de couleur

**Entrée** : Il faut la fiche d'indice affichée sur l'interface \
**Sortie** : L'écran sur le boîtier affiche le poids à atteindre pour l'épreuve capteur poids

**Materiel** :
 - 10 câbles (de couleurs différentes) et 10 résistances pull-up
 - Un esp32 display TTGO
 - Un boîtier imprimé en 3D
 

**Photos** :

<img src="data_readme/cables.jpg" width="300">


**Algorigramme** :

Voici l'algorigramme de l'épreuve des câbles de couleur :

![Câbles de couleur](data_readme/algo_cables.png)

------------------------------------

### Capteur poids

**Entrée** : Le poids à atteindre indiqué sur l'interface \
**Sortie** : 

**Materiel** :
 - Capteur de poids (ajouter ref)
 - Bras scara ??

**Photos** :

**Algorigramme** :

Voici l'algorigramme de l'épreuve du capteur de poids :

![Capteur poids](data_readme/algo_poids.png)

------------------------------------

### Bras Scara

**Entrée** : Cette épreuve nécessite de savoir quel poids à atteindre.
**Sortie** : On récupère des indices pour l'épreuve de vision.

**Materiel** :
  - Un bras scara composé de 2 dynamixels, un electro aimant, et une arduino nano.
  - Une manette.
  - Des pièces de 1,2,5 centimes pour atteindre le poids correct.
  - Une boite avec un dessus de plexiglass (pas réalisée)
  - L'adaptateur usb pour les dynamixels, le cable usb micro pour l'arduino et la prise 12v.

**Photos** :


**Lancement** 

Il y a deux launch files dans le workspace scara. L'ordre de lancement est important!

```ros2 launch scara_joy scara1.launch.py```

Il faut ensuite etre sur que la manette fonctionne, en bougeant les joysticks, des messages indiquant le fonctionnement apparaissent.
Il peut y avoir un probleme de port usb, dans ce cas il faut changer la ligne 19 dans ```emagnet.py``` pour mettre le bon port.

Ensuite on lance 

```ros2 launch scara_cpe_description scara.launch.py```

Le bras devrait bouger et se mettre a la position 0,0, et il est ensuite contrable avec la manette.


------------------------------------


### Labyrinthe

**Entrée** : Cette épreuve ne nécessite pas d'indices ou de matériel \
**Sortie** : On récupère une hélice pour l'épreuve de l'hélice ainsi qu'une liste de mots pour l'épreuve du Pepper

**Materiel** :
  - Un capteur infrarouge POLOLU-1134 pour détecter la sortie de l'hélice
  - Un esp32 beetle-C6 pour gérer le capteur
  - Une planche de plexiglass
  - Une planche de bois fine
  - Une pièce imprimée en 3D pour cacher le capteur de sortie et caler l'esp32 et le capteur
  - Des supports en bois pour tenir le labyrinthe à la verticale
  - Des murs imprimés en 3D

**Photos** :

<img src="data_readme/labyrinthe_face.jpg" width="300">
<img src="data_readme/labyrinthe_back.jpg" width="300">

------------------------------------

### Pepper

**Entrée** : La liste des mots récupérée grâce au labyrinthe \
**Sortie** : Des énigmes pour trouver quels animaux et où les placer pour l'épreuve vision.

**Materiel** :
 - Un robot Pepper
 - Un ordinateur connecté en wifi au robot

**Photos** :

<img src="data_readme/pepper.jpg" width="250">

Vous trouverez le README de l'épreuve de Pepper [ici](Pepper_challenge_4/README.md).

------------------------------------

### Hélice

**Entrée** : Il faut récuperer l'hélice et la brancher au moteur \
**Sortie** : On obtient un code à 5 chiffres permettant de récuperer le crochet de l'épreuve du fil métallique securisé par un cadenas à code

**Principe du jeu :** \
Les joueurs soufflent dans une hélice attachée à un moteur. La rotation de l’hélice est captée et traduite en une progression lumineuse affichée par 6 LEDs rouges. Pour gagner les joueurs doivent allumer les 6 LEDs.

**Materiel** : 
  - Un esp32 Beetle-c6
  - 6 LED rouges 
  - 6 résistances de 220 Ohms (Limitent le courant pour protéger les LEDs)
  - Un servo-moteur
  - Une boite imprimée en 3D
  - Une hélice avec un coté pour mettre un aimant et l'autre coté pour fixer au moteur imprimée en 3D
  - Un adaptateur moteur/hélice imprimé en 3D

**Algorigramme** \
Voici l'algorigramme de l'épreuve de l'hélice : \
<img src="data_readme/algo_helice.png" width="300">

**Montage :** \
<img src="data_readme/montage_helice.png" width="300">

**Photos** :

<img src="data_readme/boite_helice.jpg" width="300">

<img src="data_readme/adaptateur_moteur.jpg" width="100">
<img src="data_readme/adaptateur_helice.jpg" width="109">

------------------------------------

### Fil métallique

**Entrée** :  Alimentation des câbles et code pour dévérouiller le cadena\
**Sortie** : Allume 1 écran 


**Principe du jeu :** \
Un fil métallique est fixé sur un support formant un parcours. Le joueur tient un crochet relié à une poignée. L'objectif est de déplacer cet anneau du début à la fin du fil sans le toucher.
Si l'anneau touche le fil métallique, un contact est détecté, ce qui déclenche un son et le joueur perds 10 secondes.
Le joueur gagne s'il arrive au bout du parcours.

**Matériel :** 
- Fil métallique : Forme le parcours du jeu.
- ESP32 Beetle-C6 : Microcontrôleur responsable du traitement des signaux et de la communication avec le serveur.
- Résistance de 470 ohms : Limite le courant entrant dans la base du transistor.
- Transistor NPN (2222A) : Permet de contrôler le beeper avec un faible signal de l'ESP32.
- Beeper actif : Émet un son lorsque le crochet touche le fil.
- Cadenas : Sert à empêcher les joueurs de jouer avant d'avoir validé le jeu précédent.

**Technologies utilisées :**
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


**Algorigramme** \
Voici l'algorigramme de l'épreuve : \
<img src="data_readme/algo_fil.png" width="300">

**Montage :** \
<img src="data_readme/montage_fil.png" width="300">

**Photos** : \
<img src="data_readme/fil_fer.jpg" width="300">

------------------------------------

### Vision

**Entrée** : Liste d'animaux/objets et indices sur les animaux à placer et leur position \
**Sortie** : Allumage d'un des écrans pour l'épreuve des écrans symboles

**Materiel** :
 - Un ordinateur
 - Une caméra
 - Des figurines d'animaux
 - Une boite pour positionner les animaux

**Photos** :

<img src="data_readme/vision_epreuve.gif" width="300">

**Algorigramme** :

Voici l'algorigramme de l'épreuve de vision :

![Vision](data_readme/algo_vision.png)

Vous trouverez le README de l'épreuve de vision [ici](Vision_challenge_8/README.md).


------------------------------------

### Ecrans symboles

**Entrée** :  Allumage des écrans\
**Sortie** : Chaque écran affiche deux des numéros du code à 4 chiffres pour l'ouverture du coffre

**Materiel** :
 - 2 esp32 display TTGO
 - 8 boutons avec 8 résistances 10k
 - Deux boîtiers imprimés en 3D

**Photos** :

<img src="data_readme/ecrans_symboles.jpg" width="300">
<img src="data_readme/algo_symb.png" width="300">

------------------------------------

### Coffre

**Entrée** : Code donné en deux parties par l'épreuve des écrans symboles \
**Sortie** : Ouverture du coffre et accès au trésor

**Materiel** :
 - Un coffre imprimé en 3D
 - Un couvercle imprimé en 3D ouvrable grâĉe à un servomoteur
 - Un pavé numérique (Clavier matricé Arduino C5235) pour entrer le code
 - Deux LED, une rouge lorsque le code est faux, une verte lorsqu'il est bon
 - Un servomoteur SG90 pour la gestion de l'ouverture du coffre
 - Un esp32 beetle-C6

**Photos** :

<img src="data_readme/coffre_ferme.jpg" width="300">
<img src="data_readme/coffre_ouvert.jpg" width="300">

**Algorigramme** :

Voici l'algorigramme de l'épreuve du coffre :

![Coffre](data_readme/algo_coffre.png)

Vous trouverez le README du coffre [ici](Coffre_challenge_10/README.md).

------------------------------------

## Interface

### Serveur Mqqt
On utilise un ESP32 comme serveur mqqt en passant par le réseau wifi de la salle de robotique.

**Spécificités** : 

> Connexion au Wifi de la salle de robotique de CPE Lyon `CPE@IDIoTsLab`\
> Adresse IP de l'esp32 comme broker : `192.168.1.227`\
> Port du broker : `1883`\
> Connexion au serveur sécurisée par un nom d'utilisateur `escape` et un mot de passe `game`\
> Création d'un topic `escape_game/challenges`

Commandes gérées par le code `interface.py` dans le topic `escape_game/challenges` :

 - start : démarrage du compteur à rebours
 - fail_x_y : retrait de x minutes et y secondes sur le compteur
 - challenge_x : challenge validé et indices si besoin
 - challenge_10 : coffre ouvert -> arrêt compteur

Lorsque l'utilisateur gagne une épreuve, il faut envoyer "challenge_x" avec x le numéro de l'épreuve dans le topic:

    # Jeu de LEDS --> "challenge_1"
    # Débrancher les câbles colorés --> "challenge_2"
    # Capteur de poids --> "challenge_3"
    # Pepper --> "challenge_4"
    # Labyrinthe --> "challenge_5"
    # Hélice --> "challenge_6"
    # Fil métallique --> "challenge_7"
    # Ecrans symboles --> "challenge_8"
    # Vision par ordinateur --> "challenge_9"
    # Coffre avec cervo --> "challenge_10"

**Débogage** : 

Pour voir ce qui est reçu par le serveur dans un terminal Linux :
```bash
mosquitto_sub -h 192.168.1.227 -p 1883 -t escape_game/challenges -u "escape" -P "game"
```

Pour envoyer un message dans le topic par un terminal Linux :
```bash
mosquitto_pub -h 192.168.1.227 -p 1883 -t escape_game/challenges -m "message" -u "escape" -P "game"
```

### Interfaces joueur et developpeur

[Voir le readme correspondant](interfaces/README.md)

## Univers

### *Thème : "Le Laboratoire du Futur : Réactiver Nova"*

---

### *Contexte :*
L’intelligence artificielle Nova, responsable de la gestion des robots du laboratoire RoboGenesis, est tombée en panne à cause d’un sabotage. Si elle n’est pas réactivée rapidement, tous les robots du laboratoire se mettront en mode défaillance, provoquant des dégâts irréparables.

Votre mission est de progresser dans le laboratoire pour récupérer les modules nécessaires et réactiver Nova. La clé finale pour accéder à son système principal est enfermée dans un coffre sécurisé.

---

### *Épreuve 1 : "Jeu de LED"*
- *Narration :* Bienvenue dans la salle de démarrage. Nova tente de redémarrer une partie de ses systèmes. Les circuits lumineux de test doivent être calibrés.
Reproduisez les séquences lumineuses pour stabiliser l’énergie du module. Attention : chaque erreur risque de provoquer une surcharge des circuits.
- *Mécanique :*
  - Les LEDs s'allument dans un ordre précis les joueurs doivent répéter la séquence en appuyant sur des boutons.
- *Résultat :* Lorsque la bonne séquence est activée, les indices pour l'épreuve suivante s'affiche sur l'écran des joueurs.

---

### *Épreuve 2 : "Câbles colorés"*
- *Narration :* Les flux d’énergie sont stabilisés, mais les connexions entre les modules sont endommagées. Les câbles ont été rebranchés dans le désordre.
Identifiez quels câbles connecter et à quel emplacement pour rétablir le courant. Suivez les indices. 
- *Mécanique :*
  - Plusieurs câbles de couleurs différentes sont connectés à un panneau. Les joueurs doivent suivre des indices pour brancher les bons câbles au bon endroit.
- *Résultat :* Le poids à atteindre à l'épreuve suivante s'affiche.

---

### *Épreuve 3 : "Capteur de poids"*
- *Narration :* Le module énergétique suivant est instable et doit être recalibré. Pour cela, Nova nécessite un équilibre parfait des poids sur son capteur.
Trouvez la combinaison correcte d’objets pour atteindre précisément le poids cible. Attention : chaque erreur prolongera le processus de calibration. 
- *Mécanique :*
  - Les joueurs disposent de plusieurs objets de poids différents et doivent atteindre un poids cible affiché sur un écran.
- *Résultat :* Une fois le poids exact atteint, les indices pour l'épreuve suivante s'affiche sur l'écran des joueurs.

---

### *Épreuve 4 : "Labyrinthe"*
- *Narration :* Une pièce essentielle au redémarrage de Nova est tombée dans un labyrinthe complexe. Vous devez la récupérer au plus vite.
- *Mécanique :*
  - Les joueurs résolve le labyrinthe.
- *Résultat :* Une fois l’objet récupéré, il peut être utilisé dans l’épreuve suivante et la liste de mots leur permet de répondre aux questions de pepper. 

---

### *Épreuve 5 : "Pepper"*
- *Narration :* Nova, sous la forme d’un robot Pepper, teste vos intentions. Pour gagner sa confiance, vous devez répondre à ses énigmes et suivre ses instructions.
- *Mécanique :*
  - Pepper pose des questions.
- *Résultat :* Une fois les bonnes réponses données, Pepper délivre un indice pour la prochaine étape.


--- 

### *Épreuve 6 : "Hélice"*
- *Narration :* Le système de refroidissement du laboratoire est défaillant. Vous devez générer assez d’énergie par le souffle pour réactiver les ventilateurs.
- *Mécanique :* Les joueurs soufflent dans une hélice reliée à un moteur. Les LEDs indiquent la progression.
- *Résultat :* Une fois le souffle suffisant, un ventilateur s’active et une lumière verte s’allume, signalant que le laboratoire est stabilisé.

---

### *Épreuve 7 : "Fil métallique"*
- *Narration :* Le système de sécurité de Nova a été compromis. Un fil métallique fragile traverse un parcours semé d’embûches. Vous devez avancer sans le toucher, sous peine de déclencher une alarme. Restez concentrés et faites preuve de précision pour éviter le moindre contact.
- *Mécanique :* Les joueurs doivent suivre le fil métallique sans le toucher.
- *Résultat :* Une fois l’épreuve réussie, un écran s'allume.

---

### *Épreuve 8 : "Vision"*
- *Narration :* Vous activez le système de vision de Nova. Elle vous met au défi de tester ses capacités en identifiant une série d’objets ou d’animaux à partir de fragments d’images.
- *Mécanique :* Les joueurs doivent placer les bons animaux au bons endroits. 
- *Résultat :* Une fois le système de vision validé un écran s'allume 
 
---

### *Épreuve 9 : "Ecran symbole"*
- *Narration :* Pour accéder au système central de Nova, vous devez synchroniser deux écrans. Une personne doit lire les bons symboles et l’autre les sélectionner correctement.
- *Mécanique :*
  - Deux écrans STM32 affichent des symboles différents. Les joueurs doivent communiquer pour appuyer sur les bons symboles dans le bon ordre.
- *Résultat :* Une fois synchronisés, une porte ou une lumière s’ouvre, permettant d’accéder au coffre.

---

### *Épreuve 10 : "Coffre"*
- *Narration :* Toutes les données nécessaires ont été récupérées. Entrez le code pour ouvrir le coffre et accéder au module central de Nova.
Attention : Ne vous trompez pas !
- *Mécanique :*
  - Le coffre est équipé d’un servo motorisé et s’ouvre uniquement lorsque les joueurs trouvent la bonne combinaison. Les indices pour le code ont été disséminés dans les épreuves précédentes.
- *Résultat :* Une fois le coffre ouvert, les joueurs recoivent des bonbons.

### *Fin du jeu*
- *Narration :* Systèmes principaux restaurés. Analyse des données… Succès !
Félicitations, équipe de réparation. Grâce à votre ingéniosité, votre collaboration et votre courage, RoboGenesis est sauvé. Les robots ont été stabilisés et le laboratoire peut reprendre ses activités.
En signe de gratitude, voici une petite récompense pour votre bravoure. Mais rappelez-vous, le futur repose toujours entre vos mains. Continuez à inventer, explorer, et protéger.

### Solutions
Voir comment résoudre chaque épreuve dans le fichier [solutions.txt]()

## Possibilités d'amélioration

- Ajouter des épreuves supplémentaires pour augmenter la durée de jeu
- Intégrer des mécanismes de scoring pour encourager la compétition entre les joueurs
- Serveur ne dépendant pas du réseau wifi de la salle de robotique afin de pouvoir jouer dans d'autres lieux
- Ajouter des énigmes plus complexes pour augmenter la difficulté
- Intégrer des éléments de réalité augmentée pour une expérience plus immersive

## Conclusion

Pour en conclure, ce projet d'escape game a représenté une opportunité unique de combiner nos compétences en robotique, programmation, et électronique dans un contexte ludique et stimulant. En concevant un jeu complexe où chaque épreuve s'insère dans une progression logique, nous avons appris à travailler en équipe, à gérer des contraintes techniques variées et à intégrer différentes technologies.

Chaque épreuve a apporté son lot de défis techniques et créatifs. Nous avons dû résoudre des problèmes allant de la conception mécanique (ex : impression 3D pour les boîtiers) à l'optimisation de la communication entre les éléments du jeu, tout en assurant une expérience utilisateur fluide et intuitive. Ce processus nous a permis de consolider nos compétences techniques tout en développant notre esprit d'analyse et de collaboration.

Enfin, ce projet nous a offert une vision concrète de la façon dont les technologies de pointe peuvent s'intégrer dans des systèmes interactifs pour offrir une expérience immersive. La mise en place de l'univers narratif et des mécaniques de jeu a ajouté une dimension créative qui a enrichi notre compréhension du travail multidisciplinaire.
