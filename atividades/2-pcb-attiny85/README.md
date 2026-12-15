# Alarme sonoro e luminoso com ATtiny85

**Vídeo:** https://drive.google.com/file/d/1CAfgurve9iPy_13X3acFx5KOuyhjRiKI/view?usp=sharing

Circuito com ATtiny85 que faz um LED e um buzzer darem três bipes juntos, fazer uma pausa de 1 segundo e repetir. Um botão reinicia o microcontrolador. O projeto vai da simulação até a placa de circuito impresso.

## Circuito

- **Fonte:** bateria de 9 V, diodo 1N4007 (proteção contra ligação invertida) e regulador 7805, que entrega 5 V. Capacitores de 330 nF e 100 nF estabilizam a tensão.
- **LED:** pino PB0, com resistor de 470 Ω. Usa `digitalWrite`.
- **Buzzer:** pino PB1, com resistor de 100 Ω. Usa `analogWrite(BUZZER, 128)`, um PWM de 50% que faz o buzzer vibrar.
- **Reset:** pino PB5, com resistor de 10 kΩ para o 5 V e botão para o GND.

Cada bipe tem 150 ms ligado e 150 ms desligado.

## Placa

- Redonda, com 64 mm de diâmetro e duas camadas.
- Buzzer no centro e os demais componentes ao redor.
- Borne da bateria na borda e três furos M3 a 120°.
- ATtiny85 em soquete, para poder ser regravado.
- Plano de terra (GND) nas duas faces.

![Placa](imagens/3d-perspectiva.png)

## Lista de materiais

O total estimado é de R$ 78,70, sem frete. O detalhamento está em `lista-de-materiais.pdf`.

## Arquivos

- `alarme_attiny85/alarme_attiny85.ino`: código.
- `kicad/`: esquemático e placa (KiCad 10).
- `esquematico.pdf` e `imagens/`: esquemático e vistas 3D.
- `lista-de-materiais.pdf` e `.csv`: componentes e preços.
- `wokwi-diagram.json`: circuito para o Wokwi (projeto ATtiny85). O Wokwi não simula a bateria nem o regulador, então lá o chip é alimentado direto.
