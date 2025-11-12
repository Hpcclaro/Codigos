#include <SoftwareSerial.h>

// --- ESCADA ---
const int sensorBaseEscada = 3;
const int sensorTopoEscada = 2;
const int leds[] = {4, 5, 6, 7}; // 5 degraus
const int NUM_DEGRAUS = sizeof(leds) / sizeof(leds[0]);

// --- RAMPA ---
const int sensorBaseRampa = 8;
const int sensorTopoRampa = 9;

// --- BLUETOOTH ---
SoftwareSerial bluetooth(10, 11); // RX, TX

// --- VARIÁVEIS DE MOVIMENTO ---
unsigned long tempoInicioEscada = 0;
unsigned long tempoInicioRampa = 0;
bool subindoEscada = false;
bool subindoRampa = false;

// --- VELOCIDADE ---
float velocidadeRampa;
float velocidadeEscada;

// --- CONTROLE DE LEDS ---
bool ledsAtivos = false;
bool ordemSubida = true;
int degrauAtual = 0;
unsigned long tempoUltimoLed = 0;
const unsigned long INTERVALO_LED = 200;

void setup() {
  // Sensores com INPUT_PULLUP
  pinMode(sensorBaseEscada, INPUT_PULLUP);
  pinMode(sensorTopoEscada, INPUT_PULLUP);
  pinMode(sensorBaseRampa, INPUT_PULLUP);
  pinMode(sensorTopoRampa, INPUT_PULLUP);

  // LEDs da escada
  for (int i = 0; i < NUM_DEGRAUS; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], HIGH);
  }

  // Comunicação
  Serial.begin(9600);
  bluetooth.begin(9600);
}

void loop() {
  controlarLeds();

  // --- ESCADA - INÍCIO DA SUBIDA ---
  if (digitalRead(sensorBaseEscada) == LOW && !subindoEscada) {
    delay(100);
    if (digitalRead(sensorBaseEscada) == LOW) {
      subindoEscada = true;
      tempoInicioEscada = millis();
      iniciarLeds(true);
      Serial.println("Subida escada iniciada");
    }
  }

  // --- ESCADA - FIM DA SUBIDA ---
  if (digitalRead(sensorTopoEscada) == LOW && subindoEscada) {
    delay(100);
    if (digitalRead(sensorTopoEscada) == LOW) {
      float tempo = (millis() - tempoInicioEscada) / 1000.0;
      Serial.print("Escada - Subida - Tempo: ");
      Serial.println(tempo, 2);
      finalizarLeds();
      subindoEscada = false;
      velocidadeEscada = 20 / tempo;
      Serial.print("velocidade escada:");
      Serial.print(velocidadeEscada);
      Serial.println("cm/s");
      bluetooth.print("Escada;Subida;");
      bluetooth.print(tempo, 2);
      bluetooth.print(";");
      bluetooth.println(velocidadeEscada, 2);
    }
  }

  // --- RAMPA - INÍCIO DA SUBIDA ---
  if (digitalRead(sensorBaseRampa) == LOW && !subindoRampa) {
    delay(100);
    if (digitalRead(sensorBaseRampa) == LOW) {
      subindoRampa = true;
      tempoInicioRampa = millis();
      Serial.println("Subida rampa iniciada");
      bluetooth.println("Subida rampa iniciada");
    }
  }

  // --- RAMPA - FIM DA SUBIDA ---
  if (digitalRead(sensorTopoRampa) == LOW && subindoRampa) {
    delay(100);
    if (digitalRead(sensorTopoRampa) == LOW) {
      float tempo = (millis() - tempoInicioRampa) / 1000.0;
      Serial.print("Rampa - Subida - Tempo: ");
      Serial.println(tempo, 2);
      bluetooth.print("Rampa;Subida;");
      bluetooth.println(tempo, 2);
      subindoRampa = false;
      velocidadeRampa = 48 / tempo;
      Serial.print("velocidade rampa:");
      Serial.print(velocidadeRampa);
      Serial.println("cm/s");
      bluetooth.print("Rampaa;Subida;");
      bluetooth.print(tempo, 2);
      bluetooth.print(";");
      bluetooth.println(velocidadeRampa, 2);
    }
  }
}

// --- FUNÇÕES DE LEDS ---
void iniciarLeds(bool subida) {
  ledsAtivos = true;
  ordemSubida = subida;
  degrauAtual = 0;
  tempoUltimoLed = millis();
}

void finalizarLeds() {
  for (int i = 0; i < NUM_DEGRAUS; i++) {
    digitalWrite(leds[i], HIGH);
  }
  ledsAtivos = false;
}

void controlarLeds() {
  if (ledsAtivos && degrauAtual < NUM_DEGRAUS) {
    if (millis() - tempoUltimoLed >= INTERVALO_LED) {
      int idx = ordemSubida ? degrauAtual : (NUM_DEGRAUS - 1 - degrauAtual);
      digitalWrite(leds[idx], LOW);
      degrauAtual++;
      tempoUltimoLed = millis();
    }
  }
}
