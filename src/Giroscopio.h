#pragma once
#include <Arduino.h>

// Inicializa a comunicação 
void iniciarGiroscopio();

// Lê o sensor, atualiza a calibração adaptativa e devolve o movimento (moveX, moveY)
// Retorna 'true' se a leitura do sensor deu certo, ou 'false' se houve falha no fio
bool atualizarGiroscopio(int &moveX, int &moveY);