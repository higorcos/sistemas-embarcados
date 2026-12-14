// Rover autônomo que desvia de obstáculos
// Arduino UNO + ponte H L293D + sensor ultrassônico HC-SR04

// Motor esquerdo
const int EN1 = 12;   // Habilita o motor
const int IN1 = 10;
const int IN2 = 11;
// Motor direito
const int EN2 = 7;    // Habilita o motor
const int IN3 = 5;
const int IN4 = 6;
// Sensor ultrassônico
const int TRIG = 9;
const int ECHO = 8;

const int DISTANCIA_MINIMA = 10;   // cm
const int TEMPO_GIRO = 2500;       // ms (o enunciado pede de 2 a 3 segundos)
const int TEMPO_PARADO = 500;      // ms parado, para a parada ficar visível

// a) Ao ligar, inicia variáveis e pinos
void setup() {
  pinMode(EN1, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(EN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  Serial.begin(9600);
  parar();
}

void loop() {
  // b) Duas rodas no mesmo sentido
  frente();

  // c) Encontrou um obstáculo a menos de 10 cm
  float distancia = medirDistancia();
  Serial.print("Distancia (cm): ");
  Serial.println(distancia);

  if (distancia < DISTANCIA_MINIMA) {
    Serial.println("Obstaculo! Desviando...");
    parar();               // i.   para imediatamente
    delay(TEMPO_PARADO);
    girar();               // ii.  uma roda para frente e a outra para trás
    delay(TEMPO_GIRO);
    parar();               // iii. para de novo
    delay(TEMPO_PARADO);
  }                        // iv.  o loop recomeça e volta ao passo b

  delay(50);               // Intervalo entre as medições
}

// Devolve a distância em cm até o obstáculo
float medirDistancia() {
  // Pulso de 10 us no TRIG dispara o ultrassom
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  // O ECHO fica em HIGH durante o tempo de ida e volta do som (espera no máximo 30 ms)
  long duracao = pulseIn(ECHO, HIGH, 30000);
  if (duracao == 0) return 400;    // Sem eco: caminho livre

  // Som: 0,0343 cm/us. Divide por 2 porque o tempo é de ida e volta
  return duracao * 0.0343 / 2;
}

// sentido: 1 = frente, -1 = trás, 0 = parado
void motorEsquerdo(int sentido) {
  digitalWrite(IN1, sentido == 1 ? HIGH : LOW);
  digitalWrite(IN2, sentido == -1 ? HIGH : LOW);
  digitalWrite(EN1, sentido != 0 ? HIGH : LOW);
}

void motorDireito(int sentido) {
  digitalWrite(IN4, sentido == 1 ? HIGH : LOW);
  digitalWrite(IN3, sentido == -1 ? HIGH : LOW);
  digitalWrite(EN2, sentido != 0 ? HIGH : LOW);
}

void frente() {
  motorEsquerdo(1);
  motorDireito(1);
}

void girar() {
  motorEsquerdo(1);
  motorDireito(-1);
}

void parar() {
  motorEsquerdo(0);
  motorDireito(0);
}
