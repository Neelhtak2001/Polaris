#pragma once  
#include <Arduino.h>

// 1. PINOS DE HARDWARE (ESP32)

// Pinos do I2C MPU6050
const int PIN_SDA = 21;
const int PIN_SCL = 22;
const int MPU_ADDR = 0x68;

// Pinos do sensor infravermelho
const int PIN_IR_DIREITO  = 34; 
const int PIN_IR_ESQUERDO = 35; 

// 2. AJUSTES DO GIROSCÓPIO

const int SINAL_X = 1;
const int SINAL_Y = -1;
//talvez seja interessante adicionar o eixo z

const float SENSIBILIDADE_X = 150.0;
const float SENSIBILIDADE_Y = 180.0;
const int ZONA_MORTA = 2;

// Calibração adaptativa
const int   TAM_JANELA    = 50; // amostras por janela (40 x 12 ms = ~0,5 s)
const int   LIMITE_PARADO = 25; // variação máxima na janela p/ considerar "parado"
const int   OFFSET_MAX    = 3000; // ignora janelas com média absurda
const float SUAVIZACAO    = 0.15; // quão rápido o offset acompanha depois do 1º ajuste

// 3. AJUSTES DOS GESTOS OCULARES (MS)

const int LIMIAR_IR = 1900;

const unsigned long TEMPO_PISCADA_CURTA_MIN = 120;
const unsigned long TEMPO_PISCADA_CURTA_MAX = 1500;
const unsigned long TEMPO_ARRASTO_MIN       = 550;
const unsigned long TEMPO_PISCADA_LONGA_MIN = 800;  // Ex: clique direito
const unsigned long TEMPO_DOIS_OLHOS_MIN    = 600;  // Ex: centralizar cursor


// 4. AJUSTES DE CENTRALIZAÇÃO DO CURSOR

// Quantas vezes envia (-127, -127) para garantir que bateu no canto superior esquerdo
const int REPETICOES_CANTO_ZERO = 40;

// Aproximação da resolução do monitor usado.
// A centralização do protocolo BLE é relativa: ajuste estes valores ao seu monitor.
const int TELA_LARGURA = 1366;
const int TELA_ALTURA = 768;