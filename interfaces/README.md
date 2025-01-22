# README : Interface pour le jeu d'évasion

## Description du projet

Cette application est une interface utilisateur pour un jeu d'évasion (escape game). Elle permet de gérer les défis, d'afficher les indices et de contrôler le compte à rebours. L'application comprend deux fenêtres :

1. **Fenêtre développeur** : permet de surveiller l'état des défis et de contrôler manuellement certains aspects du jeu.
2. **Fenêtre utilisateur** : est utilisée par les joueurs pour recevoir des indices et visualiser le temps restant.

<img src="Images/data_readme/user_interface.png" width="400">
<img src="Images/data_readme/dev_interface.png" width="400">

## Fonctionnalités principales

- **Affichage des défis** : chaque défi a un état initial (non résolu) et un état final (résolu). Les images associées changent dynamiquement en fonction de l'avancement.
- **Compte à rebours** : un chronomètre de 1 heure est affiché au centre de chaque fenêtre et peut être démarré ou arrêté via des messages MQTT.
- **Gestion des pénalités** : possibilité de retirer du temps en cas d'erreurs des joueurs.
- **Affichage des indices** : des indices visuels ou textuels sont affichés dans la fenêtre utilisateur en fonction des défis.
- **Intégration MQTT** : communication avec des capteurs via le protocole MQTT pour recevoir des mises à jour et envoyer des commandes.

---

## Structure des fenêtres

### Fenêtre développeur

- Affichage central : un compte à rebours en grand format.
- Ligne supérieure : boutons pour démarrer ou gérer les défis manuellement.
- Ligne inférieure : outils pour appliquer des pénalités (minutes et secondes).
- Colonnes : icônes des défis, mises à jour dynamiquement.

### Fenêtre utilisateur

- Affichage central : le compte à rebours en grand format.
- Ligne supérieure : icônes des défis avec leur état actuel.
- Section inférieure : affichage des indices textuels ou visuels pour les défis en cours.

---

## Prérequis

- **Python 3.8+**
- Bibliothèques Python nécessaires :
  - `tkinter`
  - `Pillow`
  - `paho-mqtt`
  - `playsound`
- Serveur MQTT configuré avec les informations suivantes :
  - **Adresse** : `192.168.1.227`
  - **Port** : `1883`
  - **Identifiants** :
    - **Utilisateur** : `escape`
    - **Mot de passe** : `game`
  - **Topic principal** : `escape_game/challenges`

---

## Installation et configuration
1. **Se connecter au wifi de la salle de robotique de CPE Lyon** :

Si cette étape vous est impossible, vous aurez besoin de recoder toutes les épreuves afin de mettre votre wifi et mot de passe.

2. **Clonez le dépôt** : 
   ```bash
   git clone https://gitlab.com/cpelyon/rob/5eti-2024-2025/projet/Sujet_1_EscapeGame/S1_G1_Linnel_Castanier_Esmilaire_Donikian_Reche_Ludwig
   cd S1_G1_Linnel_Castanier_Esmilaire_Donikian_Reche_Ludwig/interfaces
   ```

3. **Installez les dépendances dans un environnement virtuel** : 
   ```bash
   python3 -m venv venv
   source venv/bin/activate
   pip install paho-mqtt 
   pip install pillow
   pip install playsound
   pip install tkinter
   ```

4. **Lancez le programme** :
   ```bash
   python3 interfaces.py
   ```

5. **Placez les interfaces** :

 - L'interface user doit être visible aux yeux des joueurs
 - L'interface dev ne sert qu'au developpeur donc cachez-le

---

## Utilisation

### Démarrer le jeu

1. Assurez-vous que le serveur MQTT est actif.
2. Lancez le script Python.
3. Cliquez sur le bouton "Start" dans la fenêtre développeur ou envoyez le message MQTT `start`.

### Pénalités

- Utilisez les spinbox (minutes et secondes) pour sélectionner la pénalité.
- Cliquez sur "Appliquer" pour soustraire le temps.

### Résolution des défis

- Les défis sont automatiquement mis à jour en fonction des messages MQTT reçus.
- Pour forcer la résolution d'un défi, cliquez sur son bouton dans la fenêtre développeur.

---

## Messages MQTT

### Entrants

| **Message**       | **Action**                                                        |
|-------------------|-------------------------------------------------------------------|
| `start`           | Démarre le chronomètre.                                           |
| `fail_X:Y`        | Retire X minutes et Y secondes du chronomètre.                    |
| `challenge_X`     | Marque le défi X comme résolu.                                    |
| `Poids: <value> g`| Affiche le poids dans la fenêtre utilisateur.                     |
| `challenge_10`    | Arrête le chronomètre avec un message oral de victoire.           |

### Sortants

| **Message**          | **Action**                                                     |
|----------------------|----------------------------------------------------------------|
| `go_challenge_poids` | Envoie une commande pour activer le défi lié au poids.         |
| `go_challenge_fil`   | Envoie une commande pour activer le défi lié au fil métallique.|

---
