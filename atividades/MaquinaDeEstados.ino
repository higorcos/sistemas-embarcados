#define bt1 2
#define bt2 3
#define bt3 4

#define led1 9
#define led2 10
#define led3 11
#define led4 12
#define led5 13

byte estadoMaq = 0;

byte estadoBt1 = 0; // 0-liberado; 1-pressionado
byte estadoBt2 = 0; // 0-liberado; 1-pressionado
byte estadoBt3 = 0; // 0-liberado; 1-pressionado

void setup() {
  Serial.begin(9600);
  pinMode(bt1,INPUT_PULLUP);
  pinMode(bt2,INPUT_PULLUP);
  pinMode(bt3,INPUT_PULLUP);
  pinMode(led1,OUTPUT);
  pinMode(led2,OUTPUT);
  pinMode(led3,OUTPUT);
  pinMode(led4,OUTPUT);
  pinMode(led5,OUTPUT);
}

void loop() {
  
  switch (estadoMaq) {
    case 0:
      digitalWrite(led1,HIGH);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      digitalWrite(led5,LOW);
      // Verifica se o botão Iniciar foi pressionado
      if (digitalRead(bt1)==LOW && estadoBt1==0) {
        Serial.println("1");
        estadoMaq = 1;
        estadoBt1 = 1;
      }
      // Verifica se o botão Iniciar foi liberado
      if (digitalRead(bt1)==HIGH && estadoBt1==1)
        estadoBt1 = 0;
      break;
    case 1:
      digitalWrite(led1,LOW);
      digitalWrite(led2,HIGH);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      digitalWrite(led5,LOW);
      Serial.println("2");
      delay(3000); // Tempo aquecimento da água      
      estadoMaq = 2;
      break;
    case 2:
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,HIGH);
      digitalWrite(led4,LOW);
      digitalWrite(led5,LOW);
      // Verifica se o botão "Copo OK" foi pressionado
      if (digitalRead(bt2)==LOW && estadoBt2==0) {
        Serial.println("3");
        estadoMaq = 3;
        estadoBt2 = 1;
      }
      // Verifica se o botão "Copo OK" foi liberado
      if (digitalRead(bt2)==HIGH && estadoBt2==1)
        estadoBt2 = 0;
      break;
    case 3:
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,HIGH);
      digitalWrite(led5,LOW);
      Serial.println("4");
      delay(3000);
      estadoMaq = 4;   
      break;
    case 4:
      digitalWrite(led1,LOW);
      digitalWrite(led2,LOW);
      digitalWrite(led3,LOW);
      digitalWrite(led4,LOW);
      digitalWrite(led5,HIGH);
      // Verifica se o botão "Retirar copo" foi pressionado
      if ((digitalRead(bt3)==LOW) && (estadoBt3==0)) {
        Serial.println("5");
        Serial.println("Bom café");
        estadoMaq = 0;
        estadoBt3 = 1;
      }
    // Verifica se o botão "Retirar copo" foi liberado
      if ((digitalRead(bt3)==HIGH) && (estadoBt3==1))
        estadoBt3 = 0;
  }
}
