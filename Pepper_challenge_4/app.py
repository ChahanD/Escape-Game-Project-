#!/usr/bin/env python
# -*- coding: utf-8 -*-

import qi
import sys
import time
import argparse
sys.path.append('/home/nao/.local/lib/python2.7/site-packages/paho_mqtt-1.6.1-py2.7.egg')
import paho.mqtt.client as mqtt  # Import du client MQTT


class EscapeGameMQTT(object):
    """
    Classe pour gérer l'affichage HTML sur la tablette de Pepper,
    écouter les phrases dites, et envoyer un message au serveur MQTT si nécessaire.
    """

    def __init__(self, app):
        """
        Initialisation des services nécessaires.
        """
        super(EscapeGameMQTT, self).__init__()
        app.start()
        session = app.session

        # Initialisation des services
        try:
            self.memory = session.service("ALMemory")
            print("Connexion à ALMemory réussie.")
        except Exception as e:
            print("Erreur de connexion à ALMemory : {}".format(e))
            sys.exit(1)

        try:
            self.tablet = session.service("ALTabletService")
            print("Connexion à ALTabletService réussie.")
        except Exception as e:
            print("Erreur de connexion à ALTabletService : {}".format(e))
            sys.exit(1)

        try:
            self.dialog = session.service("ALDialog")
            print("Connexion à ALDialog réussie.")
        except Exception as e:
            print("Erreur de connexion à ALDialog : {}".format(e))
            sys.exit(1)

        # Charger la page HTML sur la tablette
        try:
            self.tablet.showWebview("http://198.18.0.1/apps/Escapefinale/index.html")
            print("Page HTML chargée sur la tablette.")
        except Exception as e:
            print("Erreur lors du chargement de la page HTML : {}".format(e))

        # Configurer le dialogue
        try:
            self.dialog.setLanguage("French")

            # Décharger les topics existants
            loaded_topics = self.dialog.getLoadedTopics("French")
            for topic in loaded_topics:
                self.dialog.deactivateTopic(topic)
                self.dialog.unloadTopic(topic)

            # Charger le topic
            self.topic = self.dialog.loadTopic("/home/nao/.local/share/PackageManager/apps/Escapefinale/topfiles/ExampleDialog_frf.top")
            self.dialog.activateTopic(self.topic)

            # Souscrire au dialogue
            self.dialog.subscribe("EscapeGameMQTT")
            print("Topic activé et souscription au dialogue effectuée.")
        except Exception as e:
            print("Erreur lors de la configuration du dialogue : {}".format(e))

        # Souscription à l'événement Dialog/Answered
        self.subscriber = self.memory.subscriber("Dialog/Answered")
        self.subscriber.signal.connect(self.on_event_answered)

        # Configuration MQTT
        self.broker_address = "192.168.1.227"  # Adresse du broker MQTT
        self.broker_port = 1883
        self.username = "escape"
        self.password = "game"
        self.topic = "escape_game/challenges"

    def on_event_answered(self, value):
        """
        Callback déclenché lorsque Pepper dit une phrase.
        :param value: La phrase dite par Pepper.
        """
        print("Pepper a dit : " + value)

        # Si la phrase cible est détectée, envoyer un message au serveur MQTT
        if value == "A gauche il domine les montagnes et les forêts prêt à protéger son territoire Au centre des plaines il guide les autres animaux et les protège A droite elle surveille les plaines et les montagnes toujours prête à fuir":
            print("Phrase cible détectée, envoi du message au serveur MQTT...")
            self.send_to_server("challenge_4")

    def send_to_server(self, message):
        """
        Envoie un message au serveur MQTT.
        :param message: Le message à envoyer.
        """
        try:
            # Initialiser un client MQTT pour chaque envoi
            mqtt_client = mqtt.Client()
            mqtt_client.username_pw_set(self.username, self.password)
            mqtt_client.connect(self.broker_address, self.broker_port)

            # Publier le message
            mqtt_client.publish(self.topic, message)
            mqtt_client.loop()  # Assure l'envoi immédiat
            print("Message envoyé : {}".format(message))

            # Déconnecter le client après l'envoi
            mqtt_client.disconnect()
        except Exception as e:
            print("Erreur lors de l'envoi du message : {}".format(e))

    def cleanup(self):
        """
        Nettoyage des abonnements et services lors de l'arrêt.
        """
        print("Arrêt de l'application Escape Game.")
        try:
            self.dialog.unsubscribe("EscapeGameMQTT")
            self.dialog.deactivateTopic(self.topic)
            self.dialog.unloadTopic(self.topic)
        except Exception as e:
            print("Erreur lors de la désinscription du dialogue : {}".format(e))

        try:
            self.tablet.hideWebview()
        except Exception as e:
            print("Erreur lors de la fermeture du Webview : {}".format(e))

        sys.exit(0)

    def run(self):
        """
        Boucle principale pour maintenir le script actif.
        """
        print("Application Escape Game démarrée. Appuyez sur CTRL+C pour quitter.")
        try:
            while True:
                time.sleep(1)
        except KeyboardInterrupt:
            self.cleanup()


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--ip", type=str, default="127.0.0.1",
                        help="Adresse IP du robot. Utilisez '127.0.0.1' pour une exécution locale.")
    parser.add_argument("--port", type=int, default=9559,
                        help="Port Naoqi.")

    args = parser.parse_args()
    try:
        connection_url = "tcp://" + args.ip + ":" + str(args.port)
        app = qi.Application(["EscapeGameMQTT", "--qi-url=" + connection_url])
    except RuntimeError:
        print("Impossible de se connecter à Naoqi à l'adresse {} sur le port {}.".format(args.ip, args.port))
        sys.exit(1)

    game = EscapeGameMQTT(app)
    game.run()
