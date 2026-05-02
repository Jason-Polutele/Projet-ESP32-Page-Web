#include <WiFi.h>
#include <HTTPClient.h>
#include <WebServer.h>

// Identifiants du réseau WiFi (A compléter)
const char* ssid = "";
const char* password = "";

const char* serverName = "http://ADRESSE_DU_SERVEUR_UBUNTU/index.php";

WebServer server(80);

// Broches
int ledPin = 26;
int buzzerPin = 25;

// Canal PWM pour le buzzer
const int canalPWM = 0;

unsigned long lastSend = 0;
const unsigned long interval = 5000; // 5 secondes

// Configuration led
void handleLED() {
  digitalWrite(ledPin, HIGH);
  delay(300);
  digitalWrite(ledPin, LOW);

  server.send(200, "text/plain", "LED OK");
}

// Configuration : buzzer
void handleSON() {
  ledcWriteTone(canalPWM, 1000);
  delay(300);

  ledcWriteTone(canalPWM, 500);
  delay(300);

  ledcWriteTone(canalPWM, 0); // stop

  server.send(200, "text/plain", "BUZZER OK");
}

// Envoi d'une valeur aléatoire au serveur
void sendRandomValue() {
  if (WiFi.status() == WL_CONNECTED) {

    int valeur = random(0, 100);

    HTTPClient http;
    http.begin(serverName);
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");

    String data = "valeur=" + String(valeur);
    int code = http.POST(data);

    Serial.print("Valeur envoyée: ");
    Serial.println(valeur);

    if (code > 0) {
      Serial.print("HTTP OK: ");
      Serial.println(code);
    } else {
      Serial.print("Erreur HTTP: ");
      Serial.println(code);
    }

    http.end();
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(ledPin, OUTPUT);

  // Configuration du buzzer en PWM
  ledcSetup(canalPWM, 2000, 8);      // canal, fréquence, résolution
  ledcAttach(buzzerPin, canalPWM);

  // Connexion WiFi
  WiFi.begin(ssid, password);

  Serial.print("Connexion WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnecté !");
  Serial.println(WiFi.localIP());

  // Initialisation du générateur aléatoire
  randomSeed(analogRead(0));

  // Routes du serveur web
  server.on("/led", handleLED);
  server.on("/son", handleSON);

  server.begin();
}

void loop() {
  server.handleClient();

  // Envoi périodique toutes les 5 secondes
  if (millis() - lastSend >= interval) {
    lastSend = millis();
    sendRandomValue();
  }
}
