#include <WiFi.h>          // Gestion du WiFi sur ESP32
#include <HTTPClient.h>    // Permet d'envoyer des requêtes HTTP (GET/POST)

// Identifiants du réseau WiFi (à compléter)
const char* ssid = "";
const char* password = "";

// URL du serveur qui recevra les données (ex : http://192.168.100.150/data.php)
const char* serverName = "";

void setup() {
  Serial.begin(9600);            
  WiFi.begin(ssid, password);    // Connexion au réseau WiFi

  // Attente de la connexion
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");           // Affiche un point toutes les 500 ms
  }
}

void loop() {
  // Vérifie que l’ESP32 est toujours connecté au WiFi
  if (WiFi.status() == WL_CONNECTED) {

    // Génère une valeur aléatoire entre 0 et 99
    int valeur = random(0, 100);

    HTTPClient http;             // Objet permettant d'envoyer une requête HTTP
    http.begin(serverName);      // Prépare la connexion au serveur
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");  
    // Indique que l’on envoie des données de formulaire (POST)

    // Construction des données envoyées au serveur
    String donnee = "valeur=" + String(valeur);
    Serial.print("Donnée transmise : ");
    Serial.println(donnee);

    // Envoi de la requête POST
    int httpReponse = http.POST(donnee);

    Serial.print("Code de réponse HTTP : ");
    Serial.println(httpReponse);

    // Si la requête a réussi
    if (httpReponse > 0) {
      String payload = http.getString();   // Réponse du serveur
      Serial.print("Réponse serveur : ");
      Serial.println(payload);
    } 
    else {
      // Affiche l’erreur si la requête a échoué
      Serial.print("Erreur lors de la requête POST : ");
      Serial.println(http.errorToString(httpReponse).c_str());
    }

    http.end();  // Termine la connexion HTTP
  }

  delay(5000);   // Attend 5 secondes avant d'envoyer une nouvelle valeur
}
