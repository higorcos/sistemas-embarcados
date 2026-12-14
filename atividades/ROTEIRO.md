# Roteiro das três atividades

Entrega de todas: **15/12/2026**, link do vídeo no SIGAA, com permissão de visualização para o professor.

## 1. Calculadora (Arduino UNO)

Arquivos: `1-calculadora/calculadora/calculadora.ino`, `esquematico.pdf`, `wokwi-diagram.json`.

**No Wokwi (mais rápido):** crie um projeto Arduino UNO, cole o código em `sketch.ino` e o conteúdo de `wokwi-diagram.json` na aba `diagram.json`. O circuito já vem montado na protoboard, com todos os fios. Clique em ▶ e use os botões verde (Incrementar) e azul (Enter). Para salvar e ter um link, entre com sua conta e clique em SAVE. A imagem `simulacao-wokwi.png` mostra 2 + 3 = 101.

**Se preferir o TinkerCad** (o enunciado aceita os dois): código em modo Texto e estas ligações:

| Componente | Ligação |
|---|---|
| Display, segmentos a, b, c, d, e, f, g | D2, D3, D4, D5, D6, D7, D8, cada um com resistor de 220 Ω |
| Display, pino comum | GND (nas propriedades, escolha **Cátodo** comum) |
| LED da direita (vale 1) | D9 → 220 Ω → anodo; catodo no GND |
| LED do meio (vale 2) | D10 → 220 Ω → anodo; catodo no GND |
| LED da esquerda (vale 4) | D11 → 220 Ω → anodo; catodo no GND |
| Botão Incrementar | A0 e GND (use pinos em diagonal) |
| Botão Enter | A1 e GND (use pinos em diagonal) |

**Para mostrar no vídeo:**
1. Faça 2 + 3: incrementa até 2, Enter (display zera), incrementa até 3, Enter. Os LEDs mostram 101 (5). Enter de novo limpa tudo.
2. Faça 3 + 3 = 110 (6), o maior resultado. É por isso que três LEDs bastam.
3. `estado`: 0 espera o primeiro número, 1 espera o segundo, 2 mostra o resultado.
4. `entrada1` e `entrada0`: sem elas, segurar o botão contaria várias vezes, porque o `loop` roda milhares de vezes por segundo.
5. `INPUT_PULLUP`: o botão solto lê HIGH e pressionado lê LOW.

## 2. PCB com ATtiny85

Arquivos: `2-pcb-attiny85/kicad/alarme-attiny85.kicad_pro` (abra no KiCad), `esquematico.pdf`, `imagens/`, `lista-de-materiais.pdf`, `alarme_attiny85/alarme_attiny85.ino`.

**No TinkerCad:**

| Componente | Ligação |
|---|---|
| Bateria 9 V, + | anodo do diodo 1N4007 |
| Catodo do diodo (lado da faixa) | entrada do regulador 5 V (LM7805) e capacitor de 330 nF ao GND |
| Saída do regulador | linha de 5 V, capacitor de 100 nF ao GND |
| GND do regulador e bateria − | linha GND |
| ATtiny85 pino 8 (VCC) e pino 4 (GND) | 5 V e GND, com 100 nF entre eles |
| ATtiny85 pino 5 (PB0) | 470 Ω → anodo do LED; catodo no GND |
| ATtiny85 pino 6 (PB1) | 100 Ω → + do piezo; − no GND |
| ATtiny85 pino 1 (RESET) | 10 kΩ para 5 V e botão para GND |

Confira o nome de cada pino do regulador passando o mouse sobre ele no TinkerCad.

**Para mostrar no vídeo (3 a 5 min):**
1. Simulação: LED e buzzer dão 3 bipes, pausa de 1 s e repetem. O botão reinicia o ciclo.
2. Esquemático: a bateria de 9 V passa pelo diodo (protege contra polaridade invertida) e pelo 7805, que entrega 5 V. O LED usa saída digital e o buzzer usa saída PWM.
3. PCB: placa redonda de 64 mm, 2 camadas, buzzer no centro, 3 furos M3 a 120°. No KiCad, abra a visão 3D com Alt+3. O cobre das duas faces é o plano de terra (GND).
4. Lista de materiais: total de R$ 78,70 sem frete.

## 3. Rover

Arquivos: `3-rover/rover/rover.ino`, `kicad/rover.kicad_pro`, `esquematico.pdf`, `imagens/`. O enunciado só pede TinkerCad e vídeo; o esquemático e a placa são um extra. As ligações abaixo são as da figura do enunciado.

| L293D | Ligação |
|---|---|
| 1 (Enable 1&2) | D12 |
| 2 (Input 1) | D10 |
| 3 (Output 1) | motor esquerdo, fio vermelho |
| 4, 5, 12, 13 (GND) | GND |
| 6 (Output 2) | motor esquerdo, fio preto |
| 7 (Input 2) | D11 |
| 8 (Power 2) e 16 (Power 1) | + das pilhas (4 x 1,5 V = 6 V) |
| 9 (Enable 3&4) | D7 |
| 10 (Input 3) | D5 |
| 11 (Output 3) | motor direito, fio preto |
| 14 (Output 4) | motor direito, fio vermelho |
| 15 (Input 4) | D6 |

| HC-SR04 | Ligação |
|---|---|
| VCC | 5 V do Arduino |
| TRIG | D9 |
| ECHO | D8 |
| GND | GND |

Ligue o GND do Arduino ao − das pilhas. Não ligue o + das pilhas aos 5 V do Arduino.

**Para mostrar no vídeo (3 a 5 min):**
1. Sem obstáculo, os dois motores giram no mesmo sentido (RPM com o mesmo sinal).
2. Clique no sensor e arraste o alvo para menos de 10 cm: os motores param 0,5 s, giram em sentidos opostos por 2,5 s e param de novo.
3. Afaste o alvo durante o giro, e o Rover volta a andar para frente. Se o alvo continuar perto, ele repete a manobra.
4. Ponte H: IN1 e IN2 definem o sentido do motor; o Enable liga e desliga.
5. Distância: tempo do eco × 0,0343 cm/µs ÷ 2, porque o som vai e volta.

Se os motores girarem em sentidos opostos no passo 1, um deles está com os fios trocados.

**Placa (extra):** shield redondo de 80 mm que encaixa em cima do Arduino UNO. O sensor fica na frente, os motores nos lados e as pilhas atrás. Dois capacitores foram acrescentados em relação à figura: 100 µF nas pilhas e 100 nF no sensor, para filtrar o ruído dos motores. O DRC mostra um aviso sobre o footprint do Arduino, porque ele foi ajustado (sem o contorno e com barras de pinos no 3D); pode ignorar. Não use "Atualizar footprints da biblioteca" nele.
