
int pushbutton = 2;   // botão no pino 2
int led1 = 10;         // LED 1 (ex: vermelho)
int led2 = 11;         // LED 2 (ex: amarelo)
int led3 = 12;        // LED 3 (ex: verde)

int estado = 0;       // variável de controle do ciclo (0, 1, 2, 3)

void setup() {
  pinMode(pushbutton, INPUT_PULLUP); // botão com resistor interno
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);

  // garante tudo apagado no início
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);
}

void loop() {
  if (digitalRead(pushbutton) == LOW) {  // botão pressionado (ativo em LOW)
    estado++; // avança o estado
    if (estado > 3) estado = 0; // reinicia ciclo após o 3º LED

    // desliga todos os LEDs antes de acender o próximo
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
    digitalWrite(led3, LOW);

    // liga o LED correspondente
    if (estado == 1) digitalWrite(led1, HIGH);
    if (estado == 2) digitalWrite(led2, HIGH);
    if (estado == 3) digitalWrite(led3, HIGH);

    // aguarda soltar o botão (evita múltiplos cliques)
    while (digitalRead(pushbutton) == LOW);
    delay(100); // debounce
  }
}
