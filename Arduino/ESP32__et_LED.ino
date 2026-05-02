const int led = 26; // Broche GPIO 26 utilisée pour contrôler la LED

void setup() {
  pinMode(led, OUTPUT);   // Configure la broche 26 comme sortie
}

void loop() {

  digitalWrite(led, HIGH);  // Allume la LED
  delay(2000);              // Attend 2 secondes

  digitalWrite(led, LOW);   // Éteint la LED
  delay(2000);              // Attend 2 secondes
}
