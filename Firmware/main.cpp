/*
 * Projeto_Semaforo_Capacitação.cpp
 *
 * Created: 06/02/2026 08:57:08
 * Author : Edu Carvalho
 */ 

#define F_CPU 16000000UL // Configura clock de 16MHz para cálculos de delay.

// Bibliotecas necessárias.

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

// Mapeamento em PORTB de pinos para facilitar leitura.

#define CAR_GREEN PB0
#define CAR_YELL PB1
#define CAR_RED PB2
#define PED_GREEN PB3
#define PED_RED PB4

// Estados da Máquina de Estados Finitos (FSM)

typedef enum {
	GREEN_STATE,
	YELL_STATE,
	RED_STATE,
	ACTIVE_PED_STATE
	} TL_State;
	
// Variáveis Globais Voláteis (Modificadas por interrupt)

volatile TL_State curr_state = GREEN_STATE; 
volatile uint8_t remainder_time = 0; // Contagem regressiva em segundos
volatile uint8_t ped_click_state = 0; // Flag de pedido do pedestre

// Prototipagem

void Config_GPIO(void);
void Config_Timer1_CTC(void);
void Config_interrupt_INT0(void);
void Update_lights(void);

int main(void)
{
    // Configuração inicial de Hardware
	Config_GPIO();
	Config_Timer1_CTC();
	Config_interrupt_INT0();
	
	// Estado inicial
	curr_state = GREEN_STATE;
	remainder_time = 10;
	Update_lights();
	
	// Habilita Interrupções Globalmente
	
	sei();
	
	while(1)
	{
		// A lógica principal é controlada pelas interrupções
		
		if (ped_click_state && curr_state == GREEN_STATE) {
			if (remainder_time > 2) {
				remainder_time = 2;
			}
			// A flag ped_click_state será limpa quando o ciclo for finalizado
		}
	}
	
}

void Config_GPIO(void) {
	
	// Configura PB0 a PB4 como Saída (1)
	DDRB |= (1 << CAR_GREEN) | (1 << CAR_YELL) | (1 << CAR_RED) | (1 << PED_GREEN) | (1 << PED_RED);
	
	// Configura PD2 como entrada (0) para o botão
	DDRD &= ~(1 << DDD2);
	
	// Habilita Pull-Up interno em PD2
	PORTD |= (1 << PORTD2);
}

void Config_Timer1_CTC(void) {
	
	// Ativa o modo Clear Timer on Compare (CTC) -> WGM12 = 1
	TCCR1B |= (1 << WGM12);
	
	// Prescaler de 256, CS12 = 1. Frequência alvo = 1Hz, Clock = 16MHz.
	// OCR1A = (16000000 / (256 * 1)) -1 = 62499
	OCR1A = 62499;
	
	// Habilita interrupção de comparação no canal A
	TIMSK1 |= (1 << OCIE1A);
	
	// Inicia o Timer com Prescaler 256
	TCCR1B |= (1 << CS12);
}

void Config_interrupt_INT0(void) {
	
	// Configura disparo na borda de descida
	EICRA |= (1 << ISC01);
	EICRA &= ~(1 << ISC00);
	
	//Habilita interrupção INT0
	EIMSK |= (1 << INT0);
}

void Update_lights(void){
	
	// Limpa PORTB
	PORTB &= ~((1 << CAR_GREEN) | (1 << CAR_YELL) | (1 << CAR_RED) | (1 << PED_GREEN) | (1 << PED_RED));
	
	switch (curr_state) {
		case GREEN_STATE:
			PORTB |= (1 << CAR_GREEN) | (1 << PED_RED);
			break;
		case YELL_STATE:
			PORTB |= (1 << CAR_YELL) | (1 << PED_RED);
			break;
		case RED_STATE:
			PORTB |= (1 << CAR_RED) | (1 << PED_RED);
			break;
		case ACTIVE_PED_STATE:
			PORTB |= (1 << CAR_RED) | (1 << PED_GREEN);
			break;
	}
}

// ISR do botão (INT0)
ISR(INT0_vect) {
	// Assumimos sinal limpo para a simulação
	ped_click_state = 1;
}

// ISR DO TIMER 1 (A cada 1 segundo)
ISR(TIMER1_COMPA_vect) {
	if (remainder_time > 0) {
		remainder_time--;
	} else {
		// Transição de estados, todos os tempos em segundos
		switch (curr_state) {
			case GREEN_STATE:
				curr_state = YELL_STATE;
				remainder_time = 3;
				break;
			case YELL_STATE:
				curr_state = RED_STATE; // Vermelho para todos os semáforos (segurança)
				remainder_time = 2;
				break;
			case RED_STATE:
				if (ped_click_state) {
					curr_state = ACTIVE_PED_STATE;
					remainder_time = 10; // Tempo para travessia
					ped_click_state = 0; 
				} else {
					curr_state = GREEN_STATE;
					remainder_time = 10;
				}
				break;
			case ACTIVE_PED_STATE:
				curr_state = RED_STATE; // Volta para o vermelho de segurança
				remainder_time = 2;
				break;
		}
		Update_lights();
	}
}