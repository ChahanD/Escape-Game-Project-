#!/usr/bin/env python
# -*- coding: utf-8 -*-

import qi
import sys
import argparse

class EscapeGame(object):
    """
    Classe de base pour interagir avec Pepper via HTML et un fichier .top.
    """

    def __init__(self, app):
        """
        Initialisation des services et configuration du dialogue.
        """
        super(EscapeGame, self).__init__()
        app.start()
        session = app.session

        # Initialiser les services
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

        # Charger l'application sur la tablette
        try:
            self.tablet.showWebview("http://198.18.0.1/apps/Escapegame_ludwig/index.html")
            print("Page index.html chargée sur la tablette.")
        except Exception as e:
            print("Erreur lors du chargement de la page HTML : {}".format(e))

        # Configurer le dialogue
        try:
            self.dialog.setLanguage("French")

            # Vérifier et décharger les topics déjà chargés
            loaded_topics = self.dialog.getLoadedTopics("French")
            for topic in loaded_topics:
                print("Désactivation et déchargement du topic existant :", topic)
                self.dialog.deactivateTopic(topic)
                self.dialog.unloadTopic(topic)

            # Charger et activer le nouveau topic
            self.topic = self.dialog.loadTopic("/home/nao/.local/share/PackageManager/apps/Escapegame_ludwig/topfiles/ExampleDialog_frf.top")
            self.dialog.activateTopic(self.topic)

            # Souscrire au dialogue
            self.dialog.subscribe("EscapeGameDialog")
            print("Topic activé et souscription au dialogue effectuée.")
        except Exception as e:
            print("Erreur lors de la configuration du dialogue : {}".format(e))


    def cleanup(self):
        """
        Nettoyage des abonnements et services lors de l'arrêt.
        """
        print("Arrêt de l'application Escape Game.")
        try:
            self.dialog.unsubscribe("EscapeGameDialog")
            self.dialog.deactivateTopic(self.topic)
            self.dialog.unloadTopic(self.topic)
        except Exception as e:
            print("Erreur lors de la désinscription du dialogue : {}".format(e))

        try:
            self.tablet.hideWebview()
        except Exception as e:
            print("Erreur lors de la fermeture du Webview : {}".format(e))

        sys.exit(0)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--ip", type=str, default="127.0.0.1",
                        help="Adresse IP du robot. Utilisez '127.0.0.1' en local.")
    parser.add_argument("--port", type=int, default=9559,
                        help="Port Naoqi.")

    args = parser.parse_args()
    try:
        connection_url = "tcp://{}:{}".format(args.ip, args.port)
        app = qi.Application(["EscapeGame", "--qi-url=" + connection_url])
    except RuntimeError:
        print("Impossible de se connecter à Naoqi à l'adresse {} sur le port {}.".format(args.ip, args.port))
        sys.exit(1)

    # Lancer l'application EscapeGame
    game = EscapeGame(app)
    try:
        print("Application Escape Game démarrée. Appuyez sur CTRL+C pour quitter.")
        app.run()
    except KeyboardInterrupt:
        game.cleanup()
