#pragma once
#include <Arduino.h>
#include "SensorOcular.h"

// Inicia Bluetooth HID
void iniciarMouseBLE();

// retorna true se o pc estiver pareado e conectado
bool mouseConectado();

// move o ponteiro relativamente (X e Y)
void moverMouse(int x, int y);

// Traduz um GestoOcular em uma ação real de mouse (cliques ou o centralizar)
void executarGestoMouse(GestoOcular gesto);

//estados para caso o angulo da cabeça ja esteja no limite, comos e fosse um *levantar mouse*
void alternarPausaMouse();
bool mousePausado();

// Funções para arrasto com o clique esquerdo
void iniciarArrastoEsquerdo();
void soltarArrastoEsquerdo();
bool arrastandoEsquerdo();