# Rover autônomo com desvio de obstáculos

**Vídeo:** https://drive.google.com/file/d/1IflTCJQZjQHqprlbsVz_feJS20H8NPDA/view?usp=sharing

Robô com dois motores DC controlados por um Arduino UNO. Ele anda para frente e, quando o sensor ultrassônico detecta um obstáculo a menos de 10 cm, faz uma manobra para desviar.

## Lógica

1. Ao ligar, configura os pinos e deixa os motores parados.
2. As duas rodas giram no mesmo sentido e o Rover anda para frente.
3. Se a distância medida for menor que 10 cm:
   - para as duas rodas;
   - gira uma roda para frente e a outra para trás por 2,5 s;
   - para as duas rodas de novo;
   - volta para o passo 2.

## Ligações

| L293D | Arduino |
|---|---|
| Enable 1 (motor esquerdo) | D12 |
| Input 1 e Input 2 | D10 e D11 |
| Enable 2 (motor direito) | D7 |
| Input 3 e Input 4 | D5 e D6 |

| HC-SR04 | Arduino |
|---|---|
| TRIG | D9 |
| ECHO | D8 |

Os motores são alimentados por 4 pilhas de 1,5 V (6 V) através da ponte H L293D, que permite inverter o sentido de giro. O GND das pilhas é ligado ao GND do Arduino.

## Medição de distância

O Arduino manda um pulso de 10 µs no TRIG, e o `pulseIn` mede o tempo do eco. A distância é calculada por `tempo × 0,0343 / 2`, porque o som vai e volta. Se não houver eco em 30 ms, o caminho é considerado livre.

## Arquivos

- `rover/rover.ino`: código.
- `kicad/`, `esquematico.pdf` e `imagens/`: esquemático e placa redonda de 80 mm, em formato de shield que encaixa no Arduino.

![Placa](imagens/3d-perspectiva.png)
