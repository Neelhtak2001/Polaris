#include "SensorOcular.h"
#include "config.h"

// VARIÁVEIS INTERNAS DE ESTADO

unsigned long inicioEsq = 0; // tempo em que o olho esquerdo foi fechado
bool fechadoEsq = false;      // (true = fechado, false = aberto)
bool arrastandoEsq = false;  // (true = olho esquerdo em arrasto sustentado)

unsigned long inicioDir = 0; // tempo em que o olho direito foi fechado
bool fechadoDir = false;      // (true = fechado, false = aberto)

// Detectar se os dois olhos estão fechados ao mesmo tempo
unsigned long inicioAmbos = 0;
bool fechadosAmbos = false;
bool centralizouNesteCiclo = false;

// Trava de segurança para evitar cliques logo após o gesto dos dois olhos
unsigned long bloqueioAte = 0;

// FUNÇÕES PÚBLICAS

// Inicializa os pinos analógicos dos sensores IR
void iniciarSensorOcular() {
  pinMode(PIN_IR_DIREITO, INPUT);
  pinMode(PIN_IR_ESQUERDO, INPUT);
  Serial.println("[Ocular] Sensores IR inicializados.");
}

// Lê os dois sensores e retorna qual gesto foi executado neste ciclo
GestoOcular atualizarSensorOcular() {
  unsigned long agora = millis(); // tempo atual em milissegundos

  // Se estiver no tempo de respiro após centralizar/pausar, ignora leituras
  if (agora < bloqueioAte) {
    return GESTO_NENHUM;
  }

  // Lê os dois sensores analógicos
  int leituraDir = analogRead(PIN_IR_DIREITO);
  int leituraEsq = analogRead(PIN_IR_ESQUERDO);

  // Verifica se cada olho está fechado neste instante
  bool dirAgora = (leituraDir < LIMIAR_IR);
  bool esqAgora = (leituraEsq < LIMIAR_IR);

  // PRIORIDADE 1: DOIS OLHOS FECHADOS (ALTERNAR PAUSA / CENTRALIZAR)
  if (dirAgora && esqAgora) {
    // Cancela qualquer contagem individual que tenha começado milissegundos antes
    fechadoEsq = false;
    fechadoDir = false;

    GestoOcular gestoSoltura = GESTO_NENHUM;
    if (arrastandoEsq) {
      arrastandoEsq = false;
      gestoSoltura = GESTO_SOLTAR_ARRASTO;
    }

    if (!fechadosAmbos) {
      fechadosAmbos = true;
      inicioAmbos = agora;
      centralizouNesteCiclo = false;
    } else if (!centralizouNesteCiclo && (agora - inicioAmbos >= TEMPO_DOIS_OLHOS_MIN)) {
      centralizouNesteCiclo = true;
      bloqueioAte = agora + 400; // Dá 400ms para o usuário abrir os olhos sem clicar sem querer
      Serial.println("[Ocular] Gesto: DOIS OLHOS -> Alternar Pausa");
      return GESTO_CENTRALIZAR;
    }

    return gestoSoltura;
  } else {
    fechadosAmbos = false;
  }

  // PRIORIDADE 2: APENAS OLHO ESQUERDO (CLIQUE ESQ / DUPLO / ARRASTO)
  if (esqAgora && !fechadoEsq) { // o olho esquerdo acabou de ser fechado
    fechadoEsq = true;
    inicioEsq = agora;
    arrastandoEsq = false;
  } else if (esqAgora && fechadoEsq) { // continua fechado
    if (!arrastandoEsq && (agora - inicioEsq >= TEMPO_ARRASTO_MIN)) {
      arrastandoEsq = true;
      Serial.println("[Ocular] Olho Esq sustentado -> Iniciar arrasto");
      return GESTO_INICIAR_ARRASTO;
    }
  } else if (!esqAgora && fechadoEsq) { // o olho esquerdo acabou de ser aberto
    fechadoEsq = false;
    unsigned long duracao = agora - inicioEsq; // calcula a duração do fechamento

    if (arrastandoEsq) {
      arrastandoEsq = false;
      Serial.printf("[Ocular] Olho Esq abriu apos arrasto (%lu ms) -> Soltar\n", duracao);
      return GESTO_SOLTAR_ARRASTO;
    }

    if (duracao >= TEMPO_PISCADA_CURTA_MIN && duracao <= TEMPO_PISCADA_CURTA_MAX) {
      Serial.printf("[Ocular] Piscada Esq (%lu ms) -> Clique Esquerdo\n", duracao);
      return GESTO_CLIQUE_ESQUERDO;
    } else if (duracao >= TEMPO_PISCADA_LONGA_MIN && duracao <= 1500) {
      Serial.printf("[Ocular] Piscada Longa Esq (%lu ms) -> Duplo Clique\n", duracao);
      return GESTO_DUPLO_CLIQUE;
    }
  }

  // PRIORIDADE 3: APENAS OLHO DIREITO (CLIQUE DIREITO)
  if (dirAgora && !fechadoDir) {
    fechadoDir = true;
    inicioDir = agora;
  } else if (!dirAgora && fechadoDir) {
    fechadoDir = false;
    unsigned long duracao = agora - inicioDir;

    if (duracao >= TEMPO_PISCADA_CURTA_MIN && duracao <= TEMPO_PISCADA_CURTA_MAX) {
      Serial.printf("[Ocular] Piscada Dir (%lu ms) -> Clique Direito\n", duracao);
      return GESTO_CLIQUE_DIREITO;
    }
  }

  return GESTO_NENHUM;
}