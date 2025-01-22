# Escape Game - Pepper Robot

Cette partie consiste en une épreuve utilisant le robot Pepper. Les joueurs naviguent à travers différentes pages HTML, répondent à des questions de QCM, et interagissent avec Pepper pour résoudre des énigmes. Voici une description complète des éléments, fonctionnalités et fichiers inclus.

---

## **1. Description du Projet**
Le jeu se compose des étapes suivantes :

1. **Page d'index** : Page affichée au début avec des codes dessus pour bloquer l'accès au pepper jusqu'à l'obtention du bon code.

![index](images/code.png)

2. **Page d'accueil** : Le joueur est accueilli et invité à commencer le jeu.

![accueil](images/accueil.png)

3. **QCM** : Une série de questions à choix multiples où les bonnes réponses permettent de progresser.

![qcm](images/question.png)

4. **Pages d'erreur** : Affichées lorsque le joueur donne une mauvaise réponse.

![erreur](images/erreur.png)

5. **Félicitations** : Une page pour conclure le jeu, dévoilant des indices pour continuer l'aventure.

![finish](images/finish.png)


Pepper fournit des consignes, interagit vocalement avec les joueurs via un fichier `.top`, et envoie des messages au serveur pour signaler les étapes importantes.

---

## **2. Structure des Fichiers**

### **Fichier Python**
- **`app.py`** : Script principal qui initialise les services de Pepper (ALMemory, ALDialog, ALTabletService) et charge les fichiers HTML et `.top`.

### **Fichiers HTML**
- **`index.html`** : Page initiale affichée en permanence sur la tablette de Pepper. Cette page contient **15 boutons**, chacun associé à un code. Le joueur doit cliquer sur le bouton correspondant au **bon code** pour accéder à la page d'accueil.  
   - Le **bon code** est inscrit au dos de l’hélice récupérée après avoir complété le labyrinthe.
- **`accueil.html`** : Page d'accueil où le joueur commence le jeu.
- **`QCM1.html`** à **`QCM10.html`** : Pages de questions avec des réponses multiples. Les bonnes réponses redirigent vers la question suivante, les mauvaises vers une page d'erreur.
- **`erreur.html`** : Affiche un message d'erreur avec un robot triste et propose de réessayer.
- **`finish.html`** : Page finale pour féliciter le joueur et présenter des énigmes supplémentaires.

### **Fichiers CSS**
- **`start.css`** : Styles pour la page d'accueil.
- **`qcm.css`** : Styles pour les pages QCM, d'erreur et de félicitations.

### **Fichiers `.top`**
- **`ExampleDialog_frf.top`** : Définit les interactions vocales de Pepper, comme l'explication des consignes et les indices pour la suite de l'escape game.

---

## **3. Fonctionnalités Clés**

### **a. Interaction avec Pepper**
Pepper :
- Fournit les consignes vocales lorsque l'utilisateur dit "Bonjour".
- Fournit les indices pour la suite lorsqu'on lui touhe la main.

### **b. Système de QCM**
- Chaque question redirige en fonction des réponses :
  - **Bonne réponse** : Passe à la question suivante.
  - **Mauvaise réponse** : Redirige vers la page d'accueil. Les joueurs doivent répondre correctement à toutes les questions d'affilée pour arriver à la dernière page.

### **c. Intégration MQTT**
- Lorsque l'on touche la main du pepper, il dit la phtase suivante :`"A gauche il domine les montagnes et les forêts prêt à protéger son territoire Au centre des plaines il guide les autres animaux et les protège A droite elle surveille les plaines et les montagnes toujours prête à fuir"`, aini le message `challenge_4` est envoyé au serveur MQTT, pour que l'épreuve soit valider et qu'ils puissent passer à autre chose.

- **Installation pour le broker** :
    - Pour pouvoir communiquer avec le serveur nous avons du installer `paho-mqtt`sur le robot.
    - Pour cela nous avons récupéré la version compatible avec python 2.7 nous l'avons mis sur le `home`du robot et nous avons installer le tout grâce au setup.py. La version de paho-mqtt zippé est présente ici : [paho-mqtt](paho-mqtt-1.6.1.tar)
    - Ensuite dans le code nous devons rajouter ces deux lignes pour que paho-mqtt soit reconnu :
    ```python
    import sys
    sys.path.append('/home/nao/.local/lib/python2.7/site-packages/paho_mqtt-1.6.1-py2.7.egg')
    ```

- **Configuration du broker MQTT** :
  ```plaintext
  Adresse : 192.168.1.227
  Port : 1883
  Utilisateur : escape
  Mot de passe : game
  Topic : escape_game/challenges

### **d. Labyrinthe et Indices pour le QCM**
- Le labyrinthe contient **20 mots** affichés à son arrière. Ces mots incluent les indices nécessaires pour répondre au QCM.
- Sur ces 20 mots, **10 mots** sont sur le bon chemin dans le labyrinthe, correspondant aux bonnes réponses des questions.
- Les joueurs qui terminent correctement le labyrinthe ont donc un avantage pour résoudre le QCM.

---

## **4. Instructions de Déploiement**

1. **Connexion au Pepper**
    - Il y a deux moyens de se connecter au robot: 
        - Si le robot est connecté en ethernet : `ssh nao@pepper4.local` puis le mot de passe est `astro4student`.
        - Si le robot est connecté au wifi : Il faut etre connecté sur le même réseau que le pepper, (et de préférence sur le même réseau que le serveur pour que pepper puisse communiquer avec lui), ensuite il faut se connecter avec son adresse IP (Pour connaître son adresse IP : appuyer deux fois sur le bouton sur son torse). Dans notre cas avec pepper4 la commande est : `ssh nao@192.168.1.238`, puis le mot de passe est `astro4student`.

2. **Aller dans le bon rertoire et lancer le programme**
   - Pour naviguer jusqu'au bon dossier on tape la commande : `cd .local/share/PackageManager/apps/Escapefinale`
   - Ensuite on execute le programme : `python app.py`
   - Attention à bien être connecté au même réseau que le serveur sinon l'étape de pepper ne sera pas valider sur le serveur.
   - Si le dossier Escapefinale n'existe plus, vous pouvez copier-coller le dossier `Pepper_challenge_4` dans : `.local/share/PackageManager/apps`et ensuite lancer : `python app.py`.


3. **Tester les interactions :**
   - Accédez à la page **accueil.html** sur la tablette de Pepper.
   - Suivez les consignes vocales et interagissez avec le QCM.

---

## **5. Questions du QCM et Réponses**

### **Question 1 :**
Quel est le composant principal d'un robot pour prendre des décisions ?
- **Bonne réponse :** Processeur

### **Question 2 :**
Comment appelle-t-on un robot qui imite un humain ?
- **Bonne réponse :** Humanoïde

### **Question 3 :**
Quel composant permet à un robot de détecter son environnement ?
- **Bonne réponse :** Capteur

### **Question 4 :**
Quel est le mot pour décrire un ensemble d’instructions d’un robot ?
- **Bonne réponse :** Programme

### **Question 5 :**
Quel est le rôle du moteur dans un robot ?
- **Bonne réponse :** Mouvement

### **Question 6 :**
Quel type de robot explore les surfaces planétaires ?
- **Bonne réponse :** Rover

### **Question 7 :**
Quel mot décrit la capacité d’un robot à apprendre ?
- **Bonne réponse :** Apprentissage

### **Question 8 :**
Dans quelle industrie les robots sont-ils essentiels ?
- **Bonne réponse :** Automobile

### **Question 9 :**
Quel est le principal défi des robots autonomes ?
- **Bonne réponse :** Navigation

### **Question 10 :**
Quelle énergie les robots utilisent-ils souvent ?
- **Bonne réponse :** Solaire

---

## **6. Améliorations Futures**
- Ajouter des animations sur la tablette pour rendre le jeu encore plus immersif.
- Intégrer des réponses vocales dynamiques de Pepper en fonction des réponses aux QCM.
- Étendre les énigmes finales avec des indices interactifs.

---

Ce projet met en avant la collaboration entre les interactions vocales, les pages HTML et les capacités de navigation de Pepper pour offrir une expérience éducative et ludique.
