#include "MouseBLE.h"
#include "config.h"
#include <BleMouse.h>

BleMouse bleMouse("Polaris Air Mouse", "Espressif", 100);

static bool pausado = false;
static bool segurandoEsquerdo = false;

void iniciarArrastoEsquerdo() {
  if (!segurandoEsquerdo && bleMouse.isConnected()) {
    bleMouse.press(MOUSE_LEFT);
    segurandoEsquerdo = true;
    Serial.println("[BLE] -> Botao Esquerdo PRESSIONADO (arrasto)");
  }
}

void soltarArrastoEsquerdo() {
  if (segurandoEsquerdo) {
    bleMouse.release(MOUSE_LEFT);
    segurandoEsquerdo = false;
    Serial.println("[BLE] -> Botao Esquerdo SOLTO");
  }
}

bool arrastandoEsquerdo() {
  return segurandoEsquerdo;
}

void alternarPausaMouse() {
  pausado = !pausado;
  if (pausado) {
    soltarArrastoEsquerdo();
  }
  Serial.printf("[BLE] Movimento do cursor: %s\n", pausado ? "PAUSADO" : "ATIVO");
}

bool mousePausado() {
  return pausado;
}

void iniciarMouseBLE() {
  bleMouse.begin();
  Serial.println("[BLE] Bluetooth ativo! Aguardando conexão...");
}

bool mouseConectado() {
  if (!bleMouse.isConnected() && segurandoEsquerdo) {
    bleMouse.release(MOUSE_LEFT);
    segurandoEsquerdo = false;
  }
  return bleMouse.isConnected();
}

void moverMouse(int x, int y) {
  if (x != 0 || y != 0) {
    bleMouse.move(x, y);
  }
}

void executarGestoMouse(GestoOcular gesto) {
  switch (gesto) {
    case GESTO_CLIQUE_ESQUERDO:
      bleMouse.click(MOUSE_LEFT);
      Serial.println("[BLE] -> Clique Esquerdo");
      break;

    case GESTO_DUPLO_CLIQUE:
      bleMouse.click(MOUSE_LEFT);
      delay(60);
      bleMouse.click(MOUSE_LEFT);
      Serial.println("[BLE] -> Duplo Clique");
      break;

    case GESTO_CLIQUE_DIREITO:
      bleMouse.click(MOUSE_RIGHT);
      Serial.println("[BLE] -> Clique Direito");
      break;

    case GESTO_INICIAR_ARRASTO:
      iniciarArrastoEsquerdo();
      break;

    case GESTO_SOLTAR_ARRASTO:
      soltarArrastoEsquerdo();
      break;

    case GESTO_CENTRALIZAR:
      alternarPausaMouse();
      break;

    case GESTO_NENHUM:
    default:
      break;
  }
}