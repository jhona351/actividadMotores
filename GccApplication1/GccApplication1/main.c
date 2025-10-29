/*
 * Control de dos Servomotores con Timer1 en ATmega328P
 * F_CPU = 16MHz (Suposición clave)
 * Servo 1 (OC1A) -> Pin PB1
 * Servo 2 (OC1B) -> Pin PB2
 *
 * PWM Periodo: 20ms (50Hz)
 * Pulso 0°   : 0.7ms
 * Pulso 90°  : 1.5ms
 * Pulso 180° : 2.3ms
 */ 

// =========================================================================
// == DEFINICIONES Y BIBLIOTECAS REQUERIDAS ==
// =========================================================================

// 1. DEFINICIÓN: Frecuencia del CPU (¡CRÍTICO!)
// Debe estar ANTES de <util/delay.h>
#define F_CPU 16000000UL

// 2. BIBLIOTECA: AVR Input/Output (Define DDRB, TCCR1A, OCR1A, etc.)
#include <avr/io.h>

// 3. BIBLIOTECA: Utilidades de Retardo (Define _delay_ms())
#include <util/delay.h>

// =========================================================================
// == CONSTANTES DEL PROGRAMA ==
// =========================================================================

// Valores calculados para un prescaler de 8 y F_CPU de 16MHz
// (2,000,000 ticks/seg) -> 2000 ticks = 1ms
#define POS_0     1400  // (0.7ms * 2000)
#define POS_90    3000  // (1.5ms * 2000)
#define POS_180   4600  // (2.3ms * 2000)
#define DELAY_MS  1000  // 1 segundo de pausa

// =========================================================================
// == FUNCIONES DEL PROGRAMA ==
// =========================================================================

/**
 * @brief Configura el Timer1 para generar PWM rápido para 2 servos.
 */
void init_pwm_timer1(void) {
    // 1. Configurar pines OC1A (PB1) y OC1B (PB2) como salida
    DDRB |= (1 << PB1) | (1 << PB2);
    
    // 2. Configurar TCCR1A: Modo no-invertido en ambos canales (COM1A1=1, COM1B1=1)
    //    y parte del Modo 14 (WGM11=1)
    TCCR1A = (1 << COM1A1) | (1 << COM1B1) | (1 << WGM11);
    
    // 3. Configurar TCCR1B: Prescaler de 8 (CS11=1)
    //    y parte del Modo 14 (WGM13=1, WGM12=1)
    TCCR1B = (1 << WGM13) | (1 << WGM12) | (1 << CS11);
    
    // 4. Establecer el valor TOP (Período de 20ms) -> 39999
    // F_PWM = 16MHz / (8 * (1 + 39999)) = 16MHz / (8 * 40000) = 50Hz
    ICR1 = 39999;
    
    // 5. Establecer la posición inicial (0 grados)
    OCR1A = POS_0; // Servo 1
    OCR1B = POS_0; // Servo 2
}

/**
 * @brief Función principal
 */
int main(void) {
    // Inicializar el hardware
    init_pwm_timer1();
    
    // Esperar a que los servos lleguen a la posición inicial
    _delay_ms(DELAY_MS);
    
    // Bucle infinito
    while (1) {
        // --- SECUENCIA 1: Servo 1 (0° -> 90° -> 180°) ---
        OCR1A = POS_90;
        _delay_ms(DELAY_MS);
        
        OCR1A = POS_180;
        _delay_ms(DELAY_MS);
        
        // --- SECUENCIA 2: Servo 2 (0° -> 90° -> 180°) ---
        OCR1B = POS_90;
        _delay_ms(DELAY_MS);
        
        OCR1B = POS_180;
        _delay_ms(DELAY_MS);
        
        // --- SECUENCIA 3: Servo 1 (180° -> 90° -> 0°) ---
        OCR1A = POS_90;
        _delay_ms(DELAY_MS);
        
        OCR1A = POS_0;
        _delay_ms(DELAY_MS);
        
        // --- SECUENCIA 4: Servo 2 (180° -> 90° -> 0°) ---
        OCR1B = POS_90;
        _delay_ms(DELAY_MS);
        
        OCR1B = POS_0;
        _delay_ms(DELAY_MS);
    }
}