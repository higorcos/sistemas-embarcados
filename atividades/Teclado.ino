char caracteres[4][4] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
char senha[5]; // Senha de 4 caracteres (último é o terminador '\0'}
int cont = 0;  // Contador de caracteres

void setup()
{
  //Pinos ligados aos pinos 1, 2, 3 e 4 do teclado - Linhas são saídas
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
   
  //Pinos ligados aos pinos 5, 6, 7 e 8 do teclado - Colunas são entradas
  pinMode(8, INPUT_PULLUP);
  pinMode(9, INPUT_PULLUP);
  pinMode(10, INPUT_PULLUP);
  pinMode(11, INPUT_PULLUP);
   
  Serial.begin(9600);
  Serial.println("Aguardando acionamento das teclas...");
  Serial.println();
}
 
void loop()
{
  // Verificar qual tecla foi pressionada
  for (int ti = 3; ti<=6; ti++) //Variando as linhas (pinos do Arduino)
  {
    //Reseta o estado dos pinos das linhas
    digitalWrite(3, HIGH); // Linha 1
    digitalWrite(4, HIGH); // Linha 2
    digitalWrite(5, HIGH); // Linha 3
    digitalWrite(6, HIGH); // Linha 4
    
    //Liga a linha atual
    digitalWrite(ti, LOW);
    
    //Verifica se alguma tecla da coluna 1 foi pressionada
    if (digitalRead(8) == LOW)
    {
      imprime_linha_coluna(ti-2, 1);
      while(digitalRead(8) == LOW){} // Trava até liberar a tecla
    }

    //Verifica se alguma tecla da coluna 2 foi pressionada    
    if (digitalRead(9) == LOW)
    {
      imprime_linha_coluna(ti-2, 2);
      while(digitalRead(9) == LOW){}; // Trava até liberar a tecla
    }

    //Verifica se alguma tecla da coluna 3 foi pressionada
    if (digitalRead(10) == LOW)
    {
      imprime_linha_coluna(ti-2, 3);
      while(digitalRead(10) == LOW){} // Trava até liberar a tecla
    }

    //Verifica se alguma tecla da coluna 4 foi pressionada
    if (digitalRead(11) == LOW)
    {
      imprime_linha_coluna(ti-2, 4);
      while(digitalRead(11) == LOW){} // Trava até liberar a tecla
    }
  }
  delay(10);
}
 
void imprime_linha_coluna(int x, int y)
{
       //Imprime a tecla pressionada
       Serial.print("Linha ");
       Serial.print(x);
       Serial.print(" x Coluna ");
       Serial.print(y);
       Serial.print(" : ");
       Serial.print(caracteres[x-1][y-1]);
       senha[cont] = caracteres[x-1][y-1];
       Serial.print(" - contador ");
       Serial.print(cont+1);
       cont++;
       //Testa se foram pressionadas 4 teclas
       if (cont==4) {
          cont=0;
          Serial.print(" ");
          //Verificar se a senha é 1234
          if (strcmp(senha,"1234")==0)
            Serial.print("Senha correta!");
          else
            Serial.print("Senha incorreta!");
       }
       //Pausa para estabilizar
       delay(50);
       Serial.println();
}
