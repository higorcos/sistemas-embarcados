# Calculadora de soma (Arduino UNO)

**Vídeo:** https://drive.google.com/file/d/1IJjmaA7Blp7oRA4VdF-MtNVjRGvcSRGy/view?usp=sharing

Calculadora que soma dois números de 0 a 3. O número digitado aparece em um display de 7 segmentos e o resultado (0 a 6) aparece em binário em três LEDs.

## Como usar

1. Aperte o botão **Incrementar** até chegar no primeiro número (depois do 3 volta para o 0).
2. Aperte **Enter**. O número é guardado e o display volta a 0.
3. Escolha o segundo número e aperte **Enter**. A soma aparece nos LEDs.
4. Um novo **Enter** apaga tudo para começar outra conta.

Exemplo: 2 + 3 = 5, e os LEDs mostram 1 0 1.

## Ligações

| Componente | Pino do Arduino |
|---|---|
| Segmentos a, b, c, d, e, f, g (catodo comum, 220 Ω cada) | D2 a D8 |
| LEDs do resultado: bit 0, bit 1, bit 2 (220 Ω cada) | D9, D10, D11 |
| Botão Incrementar | A0 |
| Botão Enter | A1 |

Os botões ligam o pino ao GND e usam o pull-up interno (`INPUT_PULLUP`).

## Funcionamento do código

O programa é uma máquina de estados:

- **Estado 0:** espera o primeiro número.
- **Estado 1:** espera o segundo número.
- **Estado 2:** mostra a soma nos LEDs.

Cada Enter avança um estado. As variáveis `entrada1` e `entrada0` fazem cada aperto contar uma vez só, e um `delay(20)` filtra o repique dos botões. A função `exibeLeds` usa `bitRead` para acender cada LED de acordo com os bits da soma.

## Arquivos

- `calculadora/calculadora.ino`: código.
- `kicad/` e `esquematico.pdf`: esquemático.
- `wokwi-diagram.json`: circuito montado para o Wokwi (projeto Arduino UNO; cole o código em `sketch.ino` e este arquivo em `diagram.json`).
- `simulacao-wokwi.png`: simulação mostrando 2 + 3.
