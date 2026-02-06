# Semáforo Inteligente (ATmega328P)

Este repositório contém o projeto final do módulo C1 da capacitação em Sistemas Embarcados Virtus-CC (Arquitetura AVR). O projeto implementa um controlador de semáforo baseado em FSM (Finite State Machine), utilizando interrupções externas para priorização de pedestres e Timers de hardware para temporização precisa (Sem bloqueio de CPU).

## Funcionalidades

- **Ciclo Automático:** Operação normal Verde -> Amarelo -> Vermelho.
- **Preferência via Interrupção:** Botão de pedestre aciona uma interrupção externa (INT0) que solicita a mudança de estado imediata.
- **Temporização por Hardware:** Uso do Timer1 em modo CTC (Clear Timer on Compare) para contagem de tempo exata de 1Hz, eliminando o uso de 'delay()' bloqueante.
- **Eficiência:** A CPU permanece livre para executar outras tarefas enquanto o timer gerencia o tempo.

## Tecnologias Utilizadas 

- **Microcontrolador:** ATmega328P (8-bit AVR)
- **Linguagem:** C/C++
- **IDE:** Microchip Studio 7.0
- **Simulação:** SimulIDE 1.0+

## Pinagem (Hardware Map)

| Componente | Pino AVR | Porta/Bit | Detalhes |
| :--- | :--- | :--- | :--- |
| **LED CARRO VERDE** | 14 | 'PB0' | Saída Ativa Alta|
| **LED CARRO AMARELO** | 15 | 'PB1' | Saída Ativa Alta |
| **LED CARRO VERMELHO** | 16 | 'PB2' | Saída Ativa Alta |
| **LED PEDESTRE VERDE** | 17 | 'PB3 | Saída Ativa Alta |
| **LED PEDESTRE VERMELHO** | 18 | 'PB4' | Saída Ativa Alta |
| **BOTÃO PEDESTRE** | 4 | 'PD2' (INT0) | Entrada (Pull-up Interno Ativo) |

## Como executar a simulação

1. Instale o [SimulIDE](https://simulide.com/p/downloads/)
2. Abra o arquivo '/Simulacao/semaforo.sim1'.
3. Clique com o botão direito no microcontrolador ATmega328P > **Load Firmware**.
4. Selecione o arquivo '/Simulacao/Semaforo_projeto.hex'.
5. Pressione o botão **Start Simulation** (vermelho) no topo da tela.

## Compilação (Opcional)

Para alterar o código e recompilar:

1. Abra o projeto na pasta 'Firmware/' utilizando o Microchip Studio.
2. Certifique-se de selecionar o dispositivo **ATmega328P**.
3. Pressione 'F7' para compilar.
4. O novo '.hex' será gerado na pasta 'Debug'.

## Licença

Este projeto está sob a licença MIT - sinta-se livre para usar e modificar.
