int rele = 7;

void setup() {
  pinMode(rele, OUTPUT);
}

void loop() {
  digitalWrite(rele, HIGH);  // Liga o relé
  delay(2000);
  digitalWrite(rele, LOW);   // Desliga o relé
  delay(2000);
}
