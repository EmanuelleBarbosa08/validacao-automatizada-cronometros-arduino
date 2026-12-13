// ===================================================
// PROJETO DE AFERIÇÃO DE CRONÔMETROS
//
// S1 = START / PAUSE
// S2 = RESET
//
// BOTÃO 1 = MODE
// BOTÃO 2 = START
//
// MODOS:
// 0 = RESETANDO
// 1 = CONTÍNUO
// ===================================================


// ----------------------------
// PINOS
// ----------------------------

const int S1 = 2;
const int S2 = 3;

const int botaoModo = 4;
const int botaoStart = 5;


// ----------------------------
// MODOS
// ----------------------------

int modo = 0; // inicia RESETANDO

bool executando = false;


// ----------------------------
// TEMPOS
// ----------------------------

unsigned long tempos[] = {
  60,
  120,
  240,
  480,
  600,
  1200
};

const int quantidadeTempos = 6;
const int quantidadeCiclos = 3;

const unsigned long tempoFoto = 2000;
const unsigned long tempoEspera = 2000;


// ----------------------------
// CONTROLE
// ----------------------------

int indiceTempo = 0;
int cicloAtual = 1;
int etapa = 0;

unsigned long referencia;


// ===================================================
// SETUP
// ===================================================

void setup() {

  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);

  pinMode(botaoModo, INPUT_PULLUP);
  pinMode(botaoStart, INPUT_PULLUP);

  Serial.begin(9600);

  Serial.println("=================================");
  Serial.println("MODO ATUAL: RESETANDO");
  Serial.println("Aguardando START...");
  Serial.println("=================================");
}


// ===================================================
// LOOP
// ===================================================

void loop() {

  // ---------------------------------
  // SISTEMA PARADO
  // ---------------------------------

  if (!executando) {

    verificarModo();

    verificarStart();

    return;
  }

  // ---------------------------------
  // EXECUTANDO TESTE
  // ---------------------------------

  if (modo == 0) {

    executarResetando();
  }

  else {

    executarContinuo();
  }
}


// ===================================================
// BOTAO MODO
// ===================================================

void verificarModo() {

  static bool ultimoEstado = HIGH;

  bool estado = digitalRead(botaoModo);

  if (ultimoEstado == HIGH && estado == LOW) {

    modo = !modo;

    if (modo == 0) {

      Serial.println("Modo selecionado: RESETANDO");
    }

    else {

      Serial.println("Modo selecionado: CONTINUO");
    }

    delay(200);
  }

  ultimoEstado = estado;
}


// ===================================================
// BOTAO START
// ===================================================

void verificarStart() {

  static bool ultimoEstado = HIGH;

  bool estado = digitalRead(botaoStart);

  if (ultimoEstado == HIGH && estado == LOW) {

    iniciarTeste();

    delay(200);
  }

  ultimoEstado = estado;
}


// ===================================================
// INICIAR TESTE
// ===================================================

void iniciarTeste() {

  executando = true;

  indiceTempo = 0;
  cicloAtual = 1;
  etapa = 0;

  referencia = millis();

  acionarStartPause();

  Serial.println("---------------------------------");

  if (modo == 0) {

    Serial.println("INICIANDO MODO RESETANDO");
  }

  else {

    Serial.println("INICIANDO MODO CONTINUO");
  }

  Serial.println("---------------------------------");
}


// ===================================================
// MODO RESETANDO
// ===================================================

void executarResetando() {

  unsigned long agora = millis();

  unsigned long tempoAtual =
    tempos[indiceTempo] * 1000UL;

  if (etapa == 0) {

    if (agora - referencia >= tempoAtual) {

      acionarStartPause();

      etapa = 1;

      referencia = millis();
    }
  }

  else if (etapa == 1) {

    if (agora - referencia >= tempoFoto) {

      acionarReset();

      etapa = 2;

      referencia = millis();
    }
  }

  else if (etapa == 2) {

    if (agora - referencia >= tempoEspera) {

      indiceTempo++;

      if (indiceTempo >= quantidadeTempos) {

        indiceTempo = 0;

        cicloAtual++;

        Serial.print("Ciclo concluido: ");
        Serial.println(cicloAtual - 1);
      }

      if (cicloAtual > quantidadeCiclos) {

        finalizarTeste();
        return;
      }

      acionarStartPause();

      etapa = 0;

      referencia = millis();
    }
  }
}


// ===================================================
// MODO CONTINUO
// ===================================================

void executarContinuo() {

  unsigned long agora = millis();

  unsigned long tempoAtual;

  if (indiceTempo == 0) {

    tempoAtual = tempos[0];
  }

  else {

    tempoAtual =
      tempos[indiceTempo]
      - tempos[indiceTempo - 1];
  }

  tempoAtual *= 1000UL;

  if (etapa == 0) {

    if (agora - referencia >= tempoAtual) {

      acionarStartPause();

      etapa = 1;

      referencia = millis();
    }
  }

  else if (etapa == 1) {

    if (agora - referencia >= tempoFoto) {

      if (indiceTempo >= quantidadeTempos - 1) {

        acionarReset();

        etapa = 2;

        referencia = millis();
      }

      else {

        acionarStartPause();

        indiceTempo++;

        etapa = 0;

        referencia = millis();
      }
    }
  }

  else if (etapa == 2) {

    if (agora - referencia >= tempoEspera) {

      cicloAtual++;

      Serial.print("Ciclo concluido: ");
      Serial.println(cicloAtual - 1);

      if (cicloAtual > quantidadeCiclos) {

        finalizarTeste();
        return;
      }

      indiceTempo = 0;

      acionarStartPause();

      etapa = 0;

      referencia = millis();
    }
  }
}


// ===================================================
// FINALIZAR
// ===================================================

void finalizarTeste() {

  executando = false;

  Serial.println("=================================");
  Serial.println("TESTE CONCLUIDO");
  Serial.println("Aguardando novo comando...");
  Serial.println("=================================");
}


// ===================================================
// SOLENOIDE START/PAUSE
// ===================================================

void acionarStartPause() {

  digitalWrite(S1, HIGH);

  delay(200);

  digitalWrite(S1, LOW);
}


// ===================================================
// SOLENOIDE RESET
// ===================================================

void acionarReset() {

  digitalWrite(S2, HIGH);

  delay(200);

  digitalWrite(S2, LOW);
}
