# **README - Épreuve Vision**

## **Introduction**
L'épreuve vision consiste à identifier et positionner correctement trois animaux (ours, zèbre, girafe) dans leurs zones respectives sur un écran. Cette épreuve met en œuvre des techniques avancées de vision par ordinateur avec le modèle YOLO, ainsi qu'une communication avec un serveur via MQTT pour signaler le succès ou l'échec.

## **Matériel Utilisé**
1. **Ordinateur ou microcontrôleur :**
   - Utilisé pour exécuter le script de vision.
   - Compatible avec Python 3 et OpenCV.

2. **Webcam :**
   - Capture des images pour le traitement en temps réel.

3. **Serveur MQTT :**
   - Adresse : `192.168.1.227`.
   - Port : `1883`.

## **Technologies Utilisées**
1. **Vision par ordinateur avec YOLO :**
   - YOLOv3 est utilisé pour détecter les objets présents dans la scène.
   - Fichiers nécessaires :
     - `yolov3.cfg` : Configuration du modèle.
     - `yolov3.weights` : Poids du modèle pré-entraîné.
     - `coco.names` : Liste des noms des classes (ex. ours, zèbre, girafe).

2. **Communication MQTT :**
   - Publication des messages de succès ou d’échec.
   - Permet l’interaction avec le serveur de l’épreuve.

3. **OpenCV :**
   - Capture vidéo en temps réel.
   - Dessin des boîtes englobantes et des informations sur l'écran.

4. **Python :**
   - Langage utilisé pour le traitement, la logique de contrôle, et l’envoi des messages au serveur.

## **Fonctionnement du Code**

### **1. Initialisation**
- **Modèle YOLO** : Chargement des fichiers de configuration et des poids.
- **Webcam** : Configuration de la résolution et des paramètres d'image.
- **Client MQTT** : Connexion au broker MQTT.

### **2. Détection des Objets**
Les étapes suivantes permettent d’identifier les animaux dans l’image :
1. **Prétraitement de l’image :**
   ```python
   blob = cv2.dnn.blobFromImage(frame, 1 / 255.0, (608, 608), swapRB=True, crop=False)
   net.setInput(blob)
   ```
   - L’image est normalisée et redimensionnée pour être compatible avec le modèle YOLO.

2. **Passage dans le réseau :**
   ```python
   outputs = net.forward(net.getUnconnectedOutLayersNames())
   ```
   - YOLO retourne une liste d’objets détectés avec leur position, taille, et score de confiance.

3. **Filtrage des détections :**
   ```python
   if confidence > CONFIDENCE_THRESHOLD:
       boxes.append([x, y, w, h])
   ```
   - Seules les détections avec un score supérieur à `CONFIDENCE_THRESHOLD` (0.4) sont conservées.

4. **Suppression des doublons :**
   ```python
   indices = cv2.dnn.NMSBoxes(boxes, confidences, CONFIDENCE_THRESHOLD, NMS_THRESHOLD)
   ```
   - Élimine les boîtes englobantes redondantes.

### **3. Vérification des Zones**
Chaque objet détecté est vérifié pour s'assurer qu'il est dans la bonne zone :
```python
if label in objects_to_find and is_in_zone(x, y, w, h, objects_to_find[label]):
    zone_objects.add(label)
```
- La fonction `is_in_zone` compare les coordonnées de l'objet avec les limites de la zone définie.

### **4. Gestion du Chronomètre**
Un chronomètre impose une limite de 120 secondes par tentative :
```python
elapsed_time = time.time() - start_time
if elapsed_time > max_time and not time_expired:
    time_expired = True
    client.publish(topic, "fail_2:0")
```
- Si le temps est écoulé, un message est publié pour indiquer un malus, et l’épreuve redémarre.

### **5. Validation de l’Épreuve**
Lorsque tous les objets sont dans leurs zones respectives :
```python
if zone_objects == set(objects_to_find.keys()):
    client.publish(topic, "challenge_8")
    print("Félicitations ! Tous les objets sont dans leurs zones respectives.")
```
- Un message de succès est envoyé via MQTT.

## **Indications pour les Participants**

### **1. Fonctionnement Général**
- Trois listes contenant des objets sont données aux participants.
- Les indices fournis permettent de :
  1. Identifier les trois animaux (ours, zèbre, girafe).
  2. Comprendre où ils doivent être placés sur l'écran.

### **2. Exemples d'Indices**
#### Ours :
- **Indice pour l'identifier** : "Celui qui symbolise la force brute, la résistance face aux tempêtes et qui hiberne quand le froid arrive."
- **Position** : Gauche.

#### Zèbre :
- **Indice pour l'identifier** : "Il est l’emblème des plaines africaines, toujours en mouvement et jamais solitaire."
- **Position** : Milieu.

#### Girafe :
- **Indice pour l'identifier** : "Elle est la plus grande des terres, la plus élégante et la plus discrète."
- **Position** : Droite.

## **Résumé des Éléments Clés**
1. **Détection d’objets** : Utilisation de YOLO pour identifier les animaux dans la scène.
2. **Gestion des zones** : Vérification que chaque animal est correctement positionné.
3. **Chronométrage** : Temps limite de 120 secondes, avec publication d’un malus en cas d’échec.
4. **Communication MQTT** : Messages envoyés au serveur pour signaler le succès ou l’échec.

## **Comment Lancer le Programme**
1. **Créer un environnement virtuel** :
   ```bash
   python3 -m venv vision_env
   source vision_env/bin/activate
   ```

2. **Installer les dépendances** :
   ```bash
   pip install opencv-python numpy paho-mqtt
   ```

3. **Exécuter le script** :
   ```bash
   python3 projet.py
   ```

Il faut bien faire attention à mettre le bon indice de caméra dans le code pour que le programme fonctionne correctement:

```python
cap = cv2.VideoCapture(0)
```

Selon la caméra que vous utilisez, il faudra peut-être changer le 0 par un autre chiffre.

## **Améliorations Possibles**
1. Ajouter des messages en temps réel pour guider les participants si un objet est mal placé.
2. Optimiser les paramètres YOLO pour améliorer les détections dans des environnements variés.
3. Implémenter une sauvegarde des résultats pour une analyse post-épreuve.

## **Conclusions**

Pour en conclure, l'épreuve vision est un défi intéressant qui combine des techniques de vision par ordinateur, de communication réseau, et de gestion du temps. Les participants devront faire preuve de précision et de rapidité pour réussir. 