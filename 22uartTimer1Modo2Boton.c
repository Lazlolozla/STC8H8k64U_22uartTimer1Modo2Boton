#include "tipo_std_c.h"
#include "stc8h.h"
#include "macros.h"

#define BOTON P3_2

void delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for (i = 0; i < ms; i++) {
        for (j = 0; j < 2000; j++) {
            __asm__("nop");
        }
    }
}

void uart1_init_timer1_modo2(void)
{
    // 1. Mapear UART1 a los pines P3.0 (Rx) y P3.1 (Tx)
    P_SW1 &= ~0x30; // Bits [5:4] = 00 -> P3.0/P3.1

    // 2. Configurar P3.1 (Tx) en Push-Pull (salida fuerte)
    P3M1 &= ~(1 << 1); // P3M1.1 = 0
    P3M0 |=  (1 << 1); // P3M0.1 = 1

    // 3. Configurar UART1 en Modo 1 (8 bits, baudrate variable)
    SCON = 0x50; // REN = 1, TI = 0, RI = 0

    // 4. Configurar AUXR:
    // Bit 0 (S1ST2) = 0 -> Timer 1 es el generador de baudrate de UART1
    // Bit 6 (T1x12) = 1 -> Timer 1 en Modo 1T (reloj rápido)
    AUXR &= ~(1 << 0); // S1ST2 = 0
    AUXR |=  (1 << 6); // T1x12 = 1

    // 5. Configurar Timer 1 en Modo 2 (8-bit Auto-Reload)
    TMOD &= ~0xF0;
    TMOD |=  0x20; // Modo 2 (0x20) en el nibble alto de TMOD

    // 6. Cargar valor de recarga para 9600 baudios @ 24MHz (Modo 1T)
    // 256 - (24000000 / (32 * 9600)) = 256 - 78 = 178 (0xB2)
    TH1 = 0xB2;
    TL1 = 0xB2;

    // 7. Arrancar Timer 1 y habilitar primera transmisión
    TR1 = 1;
    TI  = 1;
}

void uart1_send_char(char c)
{
    while (!TI); // Esperar a que TI sea 1
    TI = 0;
    SBUF = c;
}

void uart1_send_string(const char *str)
{
    while (*str) {
        uart1_send_char(*str++);
    }
}

void main(void)
{
    unsigned char estado_anterior = 0xFF; // Forzar primer envío

    // P3.2 como entrada Quasi-bidireccional para el botón
    P3M1 &= ~(1 << 2);
    P3M0 &= ~(1 << 2);

    uart1_init_timer1_modo2();

    // Mensaje de prueba al arrancar
    delay_ms(100);
    uart1_send_string("\r\n--- STC8H UART1 Timer 1 Modo 2 OK ---\r\n");

    while (1) {
        unsigned char estado_actual = BOTON;

        if (estado_actual != estado_anterior) {
            delay_ms(20); // Debounce por software
            if (BOTON == estado_actual) {
                if (estado_actual == 1) {
                    uart1_send_string("1\r\n");
                } else {
                    uart1_send_string("0\r\n");
                }
                estado_anterior = estado_actual;
            }
        }
    }
}