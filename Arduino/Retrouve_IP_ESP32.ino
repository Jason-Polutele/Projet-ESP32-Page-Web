#include <WiFi.h>  // Bibliothèque pour gérer le WiFi sur l'ESP32

// Identifiants du réseau WiFi (à compléter)
const char* ssid = "";      
const char* password = "";  

void setup() {
    Serial.begin(115200);   // Initialise la communication série
    delay(1000);            

    WiFi.mode(WIFI_STA);    // Mode station (l’ESP32 se connecte à une box WiFi)
    WiFi.begin(ssid, password);  // Tentative de connexion au réseau
    Serial.println("\nConnecting");

    // Boucle d’attente jusqu’à la connexion
    while (WiFi.status() != WL_CONNECTED) {
        Serial.print(".");  // Affiche un point toutes les 100 ms
        delay(100);
    }

    // Une fois connecté
    Serial.println("\nConnected to the WiFi network");
    Serial.print("Local ESP32 IP: ");
    Serial.println(WiFi.localIP());  // Affiche l’adresse IP obtenue
}

void loop() {
    // Rien ici : le programme ne fait qu'afficher l'IP une fois connecté
}
