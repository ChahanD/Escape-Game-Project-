#include <WiFi.h>
#include <uMQTTBroker.h>

// Wi-Fi credentials
const char* ssid = "CPE@IDIoTsLab";
const char* password = "Rob4student";

// MQTT Broker instance
uMQTTBroker myBroker;

void onClientConnected(IPAddress clientIP, String clientID) {
    Serial.printf("Client connected: %s with ID: %s\n", clientIP.toString().c_str(), clientID.c_str());
}

void onClientDisconnected(IPAddress clientIP, String clientID) {
    Serial.printf("Client disconnected: %s with ID: %s\n", clientIP.toString().c_str(), clientID.c_str());
}

void setup() {
    Serial.begin(115200);

    // Connect to Wi-Fi
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.println("Connecting to Wi-Fi...");
    }
    Serial.println("Wi-Fi connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    // Start MQTT broker
    myBroker.init();
    myBroker.onClientConnected(onClientConnected);
    myBroker.onClientDisconnected(onClientDisconnected);
    Serial.println("MQTT Broker is running!");
}

void loop() {
    // Keep the broker running
    myBroker.loop();
}
