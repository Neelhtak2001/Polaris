#pragma once
#include <Arduino.h>

// Lista de todos os comandos oculares(por enquanto esses são os únicos implementados)
enum GestoOcular {
  GESTO_NENHUM,
  GESTO_CLIQUE_ESQUERDO,
  GESTO_DUPLO_CLIQUE,
  GESTO_CLIQUE_DIREITO,
  GESTO_CENTRALIZAR,
  GESTO_INICIAR_ARRASTO,
  GESTO_SOLTAR_ARRASTO
};

// pinos analógicos dos sensores IR(analogico mesmo pq o digital é so 0 ou 1, fica mais complicado difereqenciar os comandos)
void iniciarSensorOcular();

// retorna qual gesto foi executado neste ciclo
GestoOcular atualizarSensorOcular();