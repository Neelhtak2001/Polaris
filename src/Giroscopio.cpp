#include "Giroscopio.h"
#include "config.h"
#include <Wire.h>

// VARIÁVEIS INTERNAS DO MÓDULO (PRIVADAS)

float offH = 0;// Offset horizontal (drift) 
float offV = 0;// Offset vertical 

bool convergiu = false;

int amostras = 0; // Contador de amostras na janela de calibração
long somaH = 0, somaV = 0; // Acumuladores de valores para média
int16_t minH = 0, maxH = 0, minV = 0, maxV = 0; // Valores mínimo e máximo na janela de calibração

// FUNÇÕES AUXILIARES (INTERNAS)


// Lê o giroscópio e devolve os valores brutos
bool lerGiro(int16_t &gHoriz, int16_t &gVert) {

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x43);
  Wire.endTransmission(false);

  if (Wire.requestFrom(MPU_ADDR, 6, true) != 6) {
    return false;
  }

  //esse bloco le os valores e monta os inteiros de 16 bits
  Wire.read(); // GyroX (alto) - ignorado
  Wire.read(); // GyroX (baixo) - ignorado
  int gyH = Wire.read();
  int gyL = Wire.read();
  int gzH = Wire.read();
  int gzL = Wire.read();

  gHoriz = (int16_t)((gyH << 8) | gyL);
  gVert  = (int16_t)((gzH << 8) | gzL);
  return true;
}

// Atualiza o offset (drift) do giroscópio com
// base na calibração adaptativa
void atualizarOffset(int16_t h, int16_t v) {

  if (amostras == 0) {
    somaH = 0;
    somaV = 0;
    minH = maxH = h;
    minV = maxV = v;
  } //se nao tem aostra só inicializa as variáveis

  //se tem acumula os valores e atualiza os mine max
  somaH += h;
  somaV += v;

  //condições para attualizar os valores de min e max
  if (h < minH) minH = h;
  if (h > maxH) maxH = h;
  if (v < minV) minV = v;
  if (v > maxV) maxV = v;
  amostras++;

  //se a janela é menor não faz nada
  if (amostras < TAM_JANELA) return;
  amostras = 0;

  // Determina se o giroscópio está parado, no cso se existe pouca variaqção na janela de amostras
  bool parado = ((maxH - minH) < LIMITE_PARADO) && ((maxV - minV) < LIMITE_PARADO);
  float mediaH = somaH / (float)TAM_JANELA;
  float mediaV = somaV / (float)TAM_JANELA;

  // Se o giroscópio está parado e a média não é absurda, atualiza o offset
  if (parado && fabs(mediaH) < OFFSET_MAX && fabs(mediaV) < OFFSET_MAX) {
   //caso seja a primeira vez que o giroscópio está parado, inicializa o offset
    if (!convergiu) {
      offH = mediaH;
      offV = mediaV;
      convergiu = true;
      Serial.printf("[Giro] Offset inicial: H=%.1f V=%.1f\n", offH, offV);
    } else {//caso não é a primeira vez, aplica suavização para atualizar o offset
      offH += (mediaH - offH) * SUAVIZACAO;
      offV += (mediaV - offV) * SUAVIZACAO;
    }
  }
}


// FUNÇÕES PÚBLICAS 

// Inicializa a comunicação com o giroscópio
void iniciarGiroscopio() {
  Wire.begin(PIN_SDA, PIN_SCL);
  
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  Serial.println("[Giro] MPU6050 inicializado.");
}

// Lê o giroscópio, atualiza a calibração adaptativa e devolve moveX e moveY
bool atualizarGiroscopio(int &moveX, int &moveY) {
  int16_t gH, gV;

  // tenta ler o girocopio
  if (!lerGiro(gH, gV)) {
    moveX = 0;
    moveY = 0;
    return false;
  }

  // Atualiza a calibração automática em segundo plano
  atualizarOffset(gH, gV);

  // desconta o drift
  int hCorrigido = gH - (int)offH;
  int vCorrigido = gV - (int)offV;

  // Aplica a orientação e a sensibilidade definidas no config.h
  moveX = SINAL_X * (hCorrigido / SENSIBILIDADE_X);
  moveY = SINAL_Y * (vCorrigido / SENSIBILIDADE_Y);

  // zona morta (evita tremedeira qando parado)
  if (abs(moveX) < ZONA_MORTA) moveX = 0;
  if (abs(moveY) < ZONA_MORTA) moveY = 0;

  // Limita ao máximo aceito pelo protocolo Bluetooth HID (-127 a 127)
  moveX = constrain(moveX, -127, 127);
  moveY = constrain(moveY, -127, 127);

  return true;
}