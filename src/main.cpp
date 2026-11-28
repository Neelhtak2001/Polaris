#include <Arduino.h>
#include "config.h"
#include "Giroscopio.h"
#include "SensorOcular.h"
#include "MouseBLE.h"

unsigned long ultimoCiclo = 0;
const unsigned long INTERVALO_LOOP_MS = 12; // ~83 Hz (50 amostras = ~0,6 s)

void setup() {
  Serial.begin(115200);
  delay(200);

  Serial.println("=== INICIANDO POLARIS AIR MOUSE ===");

  iniciarGiroscopio();
  iniciarSensorOcular();
  iniciarMouseBLE();
}

void loop() {
  unsigned long agora = millis();

  // Controla o ritmo de execução sem bloquear o ESP32
  if (agora - ultimoCiclo < INTERVALO_LOOP_MS) {
    return;
  }
  ultimoCiclo = agora;

  int moveX = 0;
  int moveY = 0;

  // Lê o giroscópio e mantém a calibração adaptativa sempre ativa
  bool giroOk = atualizarGiroscopio(moveX, moveY);
  GestoOcular gesto = GESTO_NENHUM;

  // Só envia comandos se o Bluetooth estiver conectado
  if (mouseConectado()) {
    if (giroOk && !mousePausado()) {
      moverMouse(moveX, moveY);
    }

    gesto = atualizarSensorOcular();
    executarGestoMouse(gesto);
  }

  static unsigned long ultimoLog = 0;
  if (millis() - ultimoLog >= 300) {
    ultimoLog = millis();
    int leituraDir = analogRead(PIN_IR_DIREITO);
    int leituraEsq = analogRead(PIN_IR_ESQUERDO);

    Serial.printf("[LOG] BLE: %s | Pausa: %s | Arrasto: %s | Dir(34): %4d | Esq(35): %4d | Giro X:%3d Y:%3d\n",
                  mouseConectado() ? "OK" : "OFF",
                  mousePausado() ? "SIM" : "NAO",
                  arrastandoEsquerdo() ? "SIM" : "NAO",
                  leituraDir, leituraEsq, moveX, moveY);
    Serial.printf("[LOG] Gesto Ocular: %d\n", gesto);
  }
}