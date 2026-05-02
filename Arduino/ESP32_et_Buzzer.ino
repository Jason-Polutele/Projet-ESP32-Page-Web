const int buzzer = 25;   // Broche du buzzer

// Canal PWM utilisé pour le buzzer
const int canalPWM = 0;

void setup() {

  // Configuration du canal PWM pour le buzzer
  // canal 0, fréquence 2000 Hz, résolution 8 bits
  ledcSetup(canalPWM, 2000, 8);

  // Attache la broche du buzzer au canal PWM
  ledcAttachPin(buzzer, canalPWM);

}

void loop() {

  // Séquence de notes 
  ledcWriteTone(canalPWM, 262); // Do
  delay(300);

  ledcWriteTone(canalPWM, 294); // Ré
  delay(300);

  ledcWriteTone(canalPWM, 330); // Mi
  delay(300);

  ledcWriteTone(canalPWM, 0);   // Stop le son
  delay(1000);

}
