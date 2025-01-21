from graphviz import Digraph

# Création du graphe pour le flowchart
flowchart = Digraph("ESP32_Escape_Game", format="png")
flowchart.attr(rankdir="TB", size="10")

# Ajouter les noeuds
flowchart.node("Start", "Start", shape="ellipse")
flowchart.node("Setup", "Setup Wi-Fi and MQTT", shape="rectangle")
flowchart.node("Loop", "Main Loop", shape="diamond")
flowchart.node("Buttons", "Button Press Detected?", shape="diamond")
flowchart.node("Answering", "Answering Mode", shape="rectangle")
flowchart.node("Counter", "Counter Reached 50?", shape="diamond")
flowchart.node("Cycle", "Cycle Function", shape="rectangle")
flowchart.node("VictoryCheck", "Victory Check", shape="diamond")
flowchart.node("Victory", "Victory Function\nIncrement Cycle", shape="rectangle")
flowchart.node("Defeat", "Defeat Function\nReset Cycle", shape="rectangle")
flowchart.node("MQTTPublish", "Publish MQTT Message:\nchallenge_1", shape="rectangle")
flowchart.node("End", "End", shape="ellipse")

# Ajouter les connexions
flowchart.edge("Start", "Setup")
flowchart.edge("Setup", "Loop")
flowchart.edge("Loop", "Buttons", label="Looping")
flowchart.edge("Buttons", "Answering", label="Yes")
flowchart.edge("Buttons", "Counter", label="No")
flowchart.edge("Counter", "Cycle", label="Yes")
flowchart.edge("Counter", "Loop", label="No")
flowchart.edge("Answering", "VictoryCheck", label="Completed Answering")
flowchart.edge("VictoryCheck", "Victory", label="Correct Answer")
flowchart.edge("VictoryCheck", "Defeat", label="Wrong Answer")
flowchart.edge("Victory", "MQTTPublish", label="Cycle 3 Completed")
flowchart.edge("Victory", "Loop", label="Continue")
flowchart.edge("Defeat", "Loop", label="Reset")
flowchart.edge("MQTTPublish", "End", label="Game Completed")

# Générer le diagramme
file_path = "ESP32_Escape_Game_Flowchart"
flowchart.render(file_path, format='png', cleanup=True)
file_path
