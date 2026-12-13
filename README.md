**Solução Automatizada para Validação de Instrumentos de Medição Digitais**

Sistema embarcado baseado em Arduino Uno desenvolvido como projeto de Iniciação Científica (Fatec São Bernardo do Campo) em parceria com a empresa Balitek, com o objetivo de automatizar o processo de aferição de cronômetros digitais, eliminando erros de acionamento humano e aumentando a repetibilidade metrológica.

- Problema e Ganho de Produtividade

O processo manual de calibração de cronômetros digitais exige acompanhamento contínuo do operador e leva cerca de 2h25min por ensaio completo.
Com a automação dos disparos e a implementação da lógica de Modo Contínuo (onde as leituras são pausadas para captura sem necessidade de zerar o ciclo a cada intervalo), o tempo estimado de ensaio caiu para 1h, representando uma redução de 58,6% (85 minutos economizados por ensaio) sem perda de precisão nos intervalos exigidos (60s, 120s, 240s, 480s, 600s e 1200s).

- Arquitetura e Funcionamento

• Controlador: Arduino Uno (lógica de temporização, seleção de modos e controle de ciclos).
• Atuadores: Solenóides lineares de 5V (simulados via LEDs/ Motor DC na etapa de validação virtual) para acionamento simultâneo dos botões do cronômetro padrão e do cronômetro sob teste.
• Interface de Operação:
	• Botão MODE: Alterna entre Modo Resetando (zera a cada intervalo) e Modo Contínuo (pausa para leitura/foto e retoma a contagem).
	• Botão START: Inicia a execução automática de 3 ciclos completos consecutivos.
  
### Fluxograma da Lógica de Controle
![Fluxograma da Lógica](fluxograma_logica.png)

### Circuito Simulado no Tinkercad
![Circuito Tinkercad](circuito_tinkercad.png)

### Circuito Simulado no Tinkercad adaptado 
![Circuito Tinkercad](circuito_adaptado_tinkercad.png)

- Ferramentas Utilizadas

• Arduino IDE (C/C++): Desenvolvimento do firmware de controle e máquina de estados.
• Tinkercad Circuits: Prototipagem virtual, validação eletrônica e testes de lógica via Monitor Serial.
• Autodesk Inventor & Tinkercad 3D: Modelagem preliminar da bancada mecânica com morsas ajustáveis.

- Próximos Passos (Escopo Futuro para os próximos ingressantes do projeto)

• Montagem física da bancada eletromecânica com solenóides de 5V e morsas alinhadas.
• Integração com webcam e algoritmos de Visão Computacional (OCR) para leitura e registro automático dos displays digitais.

Autoria

Desenvolvido por Emanuelle de Souza Barbosa — Estudante de Automação Industrial (Fatec SBC) | Técnica em Informática (ETEC Jorge Street).
