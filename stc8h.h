#ifndef STC8H_H
#define STC8H_H

#include "tipo_std_c.h"

// --- Puerto 3 ---
__sfr __at (0xB0) P3;
__sbit __at (0xB0) P3_0;
__sbit __at (0xB1) P3_1;
__sbit __at (0xB2) P3_2; // Botón en P3.2

// Configuración de Modo E/S de Puerto 3
__sfr __at (0xB1) P3M1;
__sfr __at (0xB2) P3M0;

// --- Timers y Control de Sistema ---
__sfr __at (0x88) TCON;
__sfr __at (0x89) TMOD;
__sfr __at (0x8A) TL0;
__sfr __at (0x8C) TH0;
__sfr __at (0x8B) TL1; // Timer 1 Low Byte
__sfr __at (0x8D) TH1; // Timer 1 High Byte
__sfr __at (0x8E) AUXR;

// Banderas de TCON
__sbit __at (0x8C) TR0; // TCON.4 (Timer 0 Run)
__sbit __at (0x8D) TF0; // TCON.5 (Timer 0 Flag)
__sbit __at (0x8E) TR1; // TCON.6 (Timer 1 Run)
__sbit __at (0x8F) TF1; // TCON.7 (Timer 1 Flag)

// --- UART1 ---
__sfr __at (0x98) SCON;
__sfr __at (0x99) SBUF;

__sbit __at (0x98) RI;  // SCON.0
__sbit __at (0x99) TI;  // SCON.1

// --- Conmutación de Periféricos ---
__sfr __at (0xA2) P_SW1; // Pin Switch Register 1

#endif