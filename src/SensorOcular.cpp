#include "SensorOcular.h"
#include "config.h"

// VARIÁVEIS INTERNAS DE ESTADO

unsigned long inicioEsq = 0;// tempo em que o olho esquerdo foi fechado
bool fechadoEsq = false;// (true = fechado, false = aberto)

unsigned long inicioDir = 0;// tempo em que o olho direito foi fechado
bool fechadoDir = false;// (true = fechado, false = aberto)

// detectar se os dois olhos estão fechados ao mesmo tempo
unsigned long inicioAmbos = 0;
bool fechadosAmbos = false;
bool centralizouNesteCiclo = false;

// rava de segurança para evitar cliques logo após abrir os dois olhos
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
  unsigned long agora = millis();// tempo atual em milissegundos

  // Se estiver no tempo de respiro após centralizar, ignora leituras
  if (agora < bloqueioAte) {
    return GESTO_NENHUM;
  }

  // Lê os dois sensores analógicos
  int leituraDir = analogRead(PIN_IR_DIREITO);
  int leituraEsq = analogRead(PIN_IR_ESQUERDO);

  // Verifica se cada olho está fechado neste instante
  bool dirAgora = (leituraDir < LIMIAR_IR);
  bool esqAgora = (leituraEsq < LIMIAR_IR);

  
  // PRIORIDADE 1: DOIS OLHOS FECHADOS (CENTRALIZAR CURSOR)
  
  if (dirAgora && esqAgora) {
    // Cancela qualquer contagem individual que tenha começado milissegundos antes
    fechadoEsq = false;
    fechadoDir = false;

    if (!fechadosAmbos) {
      fechadosAmbos = true;
      inicioAmbos = agora;
      centralizouNesteCiclo = false;
    } 
    else if (!centralizouNesteCiclo && (agora - inicioAmbos >= TEMPO_DOIS_OLHOS_MIN)) {
      centralizouNesteCiclo = true;
      bloqueioAte = agora + 400; // Dá 400ms para o usuário abrir os olhos sem clicar sem querer
      Serial.println("[Ocular] Gesto: DOIS OLHOS -> Centralizar");
      return GESTO_CENTRALIZAR;
    }

    return GESTO_NENHUM;
  } else {
    fechadosAmbos = false;
  }

  // PRIORIDADE 2: APENAS OLHO ESQUERDO (CLIQUE ESQ / DUPLO)
  
  if (esqAgora && !fechadoEsq) {// o olho esquerdo acabou de ser fechado
    fechadoEsq = true;
    inicioEsq = agora;
  } 
  else if (!esqAgora && fechadoEsq) {// o olho esquerdo acabou de ser aberto
    fechadoEsq = false;
    unsigned long duracao = agora - inicioEsq;// calcula a duração do fechamento do olho esquerdo

    //condições para determinar se foi um clique ou duplo clique
    if (duracao >= TEMPO_PISCADA_CURTA_MIN && duracao <= TEMPO_PISCADA_CURTA_MAX) {
      Serial.printf("[Ocular] Piscada Esq (%lu ms) -> Clique Esquerdo\n", duracao);
      return GESTO_CLIQUE_ESQUERDO;
    } 
    else if (duracao >= TEMPO_PISCADA_LONGA_MIN && duracao <= 1500) {
      Serial.printf("[Ocular] Piscada Longa Esq (%lu ms) -> Duplo Clique\n", duracao);
      return GESTO_DUPLO_CLIQUE;
    }
  }

  // PRIORIDADE 3: APENAS OLHO DIREITO (CLIQUE DIREITO)

  if (dirAgora && !fechadoDir) {
    fechadoDir = true;
    inicioDir = agora;
  } 
  else if (!dirAgora && fechadoDir) {
    fechadoDir = false;
    unsigned long duracao = agora - inicioDir;

    if (duracao >= TEMPO_PISCADA_CURTA_MIN && duracao <= TEMPO_PISCADA_CURTA_MAX) {
      Serial.printf("[Ocular] Piscada Dir (%lu ms) -> Clique Direito\n", duracao);
      return GESTO_CLIQUE_DIREITO;
    }
  }

  return GESTO_NENHUM;
}