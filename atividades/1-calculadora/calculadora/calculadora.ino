// Calculadora de soma de dois números (0 a 3) - Arduino UNO
// Display de 7 segmentos (catodo comum) mostra o número que está sendo digitado.
// Três LEDs mostram o resultado da soma em binário (0 a 6).

const int segmentos[7] = {2, 3, 4, 5, 6, 7, 8};  // pinos dos segmentos a, b, c, d, e, f, g
const int leds[3] = {9, 10, 11};                 // bit 0 (vale 1), bit 1 (vale 2), bit 2 (vale 4)
const int Botao1 = A0;                           // Incrementa o número
const int Botao0 = A1;                           // Enter

// Segmentos acesos (1) para cada dígito:  a  b  c  d  e  f  g
const int digitos[4][7] = {
  {1, 1, 1, 1, 1, 1, 0},  // 0
  {0, 1, 1, 0, 0, 0, 0},  // 1
  {1, 1, 0, 1, 1, 0, 1},  // 2
  {1, 1, 1, 1, 0, 0, 1}   // 3
};

int valor1 = 0, valor2 = 0;
int MAX = 3;          // Valor máximo (0 a 3)
int cont = 0;         // Contador que incrementa a cada pressionamento do botão
int entrada1 = 0;     // Estado do botão 1 (Dígitos): 0 livre, 1 pressionado
int entrada0 = 0;     // Estado do botão 0 (Enter):   0 livre, 1 pressionado
int estado = 0;       // Estado do sistema:
                      //   0: entrada do primeiro valor
                      //   1: entrada do segundo valor
                      //   2: cálculo efetuado e resultado nos LEDs

void setup() {
  for (int i = 0; i < 7; i++) pinMode(segmentos[i], OUTPUT);
  for (int i = 0; i < 3; i++) pinMode(leds[i], OUTPUT);
  pinMode(Botao1, INPUT_PULLUP);  // Pull-up interno: solto = HIGH, pressionado = LOW
  pinMode(Botao0, INPUT_PULLUP);
  exibeLeds(0);
}

void loop() {
  exibeDisplay(cont);

  // Botão 1 pressionado: passa para o próximo número (depois do 3 volta ao 0)
  if (digitalRead(Botao1) == LOW && entrada1 == 0) {
    entrada1 = 1;
    if (estado != 2) {            // Com o resultado na tela, só o Enter funciona
      cont++;
      if (cont > MAX) cont = 0;
    }
    delay(20);                    // Espera o contato do botão estabilizar (bounce)
  }
  // Botão 1 liberado
  if (digitalRead(Botao1) == HIGH && entrada1 == 1) {
    entrada1 = 0;
    delay(20);
  }

  // Enter pressionado: avança a máquina de estados
  if (digitalRead(Botao0) == LOW && entrada0 == 0) {
    entrada0 = 1;
    switch (estado) {
      case 0:                     // Guarda o primeiro número
        valor1 = cont;
        cont = 0;
        estado = 1;
        break;
      case 1:                     // Guarda o segundo número e mostra a soma
        valor2 = cont;
        exibeLeds(valor1 + valor2);
        estado = 2;
        break;
      case 2:                     // Limpa tudo para uma nova soma
        cont = 0;
        exibeLeds(0);
        estado = 0;
        break;
    }
    delay(20);
  }
  // Enter liberado
  if (digitalRead(Botao0) == HIGH && entrada0 == 1) {
    entrada0 = 0;
    delay(20);
  }
}

// Acende os segmentos que formam o número n no display
void exibeDisplay(int n) {
  for (int i = 0; i < 7; i++) digitalWrite(segmentos[i], digitos[n][i]);
}

// Mostra o valor em binário nos três LEDs (bitRead devolve o bit i do valor)
void exibeLeds(int valor) {
  for (int i = 0; i < 3; i++) digitalWrite(leds[i], bitRead(valor, i));
}
