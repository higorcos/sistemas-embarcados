// Alarme sonoro e luminoso - ATtiny85
// Dá 3 bipes curtos (LED e buzzer juntos), faz uma pausa e repete.

const int LED = 0;      // PB0 (pino 5 do CI) - saída digital
const int BUZZER = 1;   // PB1 (pino 6 do CI) - saída PWM

const int BIPES = 3;            // Bipes por ciclo
const int TEMPO_BIPE = 150;     // ms ligado e ms desligado em cada bipe
const int TEMPO_PAUSA = 1000;   // ms de silêncio entre os ciclos

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
}

void loop() {
  for (int i = 0; i < BIPES; i++) {
    digitalWrite(LED, HIGH);
    analogWrite(BUZZER, 128);   // PWM com 50% de ciclo ativo: onda quadrada que faz o buzzer soar
    delay(TEMPO_BIPE);

    digitalWrite(LED, LOW);
    analogWrite(BUZZER, 0);     // PWM em 0%: silêncio
    delay(TEMPO_BIPE);
  }
  delay(TEMPO_PAUSA);
}
