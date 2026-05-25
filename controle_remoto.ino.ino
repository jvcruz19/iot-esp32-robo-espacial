#define LED_VERDE 4
#define LED_VERMELHO 16
#define BOTAO 18
#define VRX 34
#define VRY 35

volatile bool botaoPressionado = false;
bool sistemaPausado = false;
unsigned long ultimoClique = 0;

void IRAM_ATTR alternarSistema() {
  botaoPressionado = true;
}

void setup() {

  Serial.begin(115200);

  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(BOTAO, INPUT_PULLUP);

  attachInterrupt(
    digitalPinToInterrupt(BOTAO),
    alternarSistema,
    FALLING
  );
}

void loop() {

  int valorX = analogRead(VRX);
  int valorY = analogRead(VRY);

  if (botaoPressionado) {
    unsigned long tempoAtual = millis();
    if (tempoAtual - ultimoClique > 200) {
      sistemaPausado = !sistemaPausado;
      ultimoClique = tempoAtual;
    }
    botaoPressionado = false;
  }
  if (sistemaPausado) {
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_VERMELHO, HIGH);
    Serial.println("Comando enviado: DESLIGAR");
  } else {
    
    //TODO CÓDIGO QUE VAI FUNCIONAR DEVE FICAR AQUI

    digitalWrite(LED_VERDE, HIGH);
    digitalWrite(LED_VERMELHO, LOW);

     // DIREITA
    if (valorX > 3000) {
    Serial.println("Comando: Esquerda");
  }
    // ESQUERDA
    else if (valorX < 1000) {
    Serial.println("Comando: Direita");
  }
    // CIMA
    else if (valorY > 3000) {
    Serial.println("Comando: Cima");
  }
  // BAIXO
  else if (valorY < 1000) {
    Serial.println("Comando: Baixo");
  }

  delay(200);
  }
}