# 22uartTimer1Modo2Boton - STC8H8K64U

Proyecto de comunicación serie UART1 utilizando el **Timer 1 en Modo 2 (8-bit Auto-Reload)** para la generación de baudrate en el microcontrolador **STC8H8K64U**.

## 📋 Descripción

El programa detecta el estado de un pulsador conectado al pin `P3.2` (lógica *sinking*) y transmite por el puerto serie `UART1` (a 9600 baudios):
- **`1`**: Botón en reposo (pull-up activo).
- **`0`**: Botón presionado (conecta a GND).

### ⚙️ Características Técnicas
- **MCU:** STC8H8K64U @ 24 MHz (FOSC calibrado).
- **UART1:** 9600 baudios, 8N1 (pines `P3.0` Rx, `P3.1` Tx).
- **Generador de Baudrate:** Timer 1 en Modo 2 (8 bits autorrecarga) en Modo 1T (`TH1 = 0xB2`).
- **Debounce:** Filtro por software de 20 ms.

## 🛠️ Herramientas de Desarrollo

- **Compilador:** `sdcc`
- **Programador:** `stcgal`
- **Monitor Serial:** `picocom`
- **Entorno:** Linux / Bash

## 🚀 Uso

```bash
# Compilar el proyecto
make

# Compilar y flashear al microcontrolador
make flash

# Abrir el monitor serie a 9600 baudios
make monitor

# Limpiar archivos generados
make clean
