#include "MouseBLE.h"
#include "config.h"
#include <BleMouse.h>


BleMouse bleMouse("Polaris Air Mouse", "Espressif", 100);


// FUNÇÕES DE CONTROLE DE PAUSA DO MOUSE BLE

static bool pausado = false;

void alternarPausaMouse() {
  pausado = !pausado;
  Serial.printf("[BLE] Movimento do cursor: %s\n", pausado ? "PAUSADO" : "ATIVO");
}

bool mousePausado() {
  return pausado;
}


// FUNÇÕES PÚBLICAS DE INTERAÇÃO COM O MOUSE BLE

void iniciarMouseBLE() {
  bleMouse.begin();
  Serial.println("[BLE] Bluetooth ativo! Aguardando conexão...");
}

bool mouseConectado() {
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

    case GESTO_CENTRALIZAR:
        alternarPausaMouse();
      break;
    case GESTO_NENHUM:
    default:
      break;
  }
}