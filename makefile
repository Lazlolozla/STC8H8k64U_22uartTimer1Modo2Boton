TARGET   = 22uartTimer1Modo2Boton
MCU      = stc8g
FOSC     = 24000
BAUD     = 19200
PORT     = /dev/ttyUSB0

CC       = sdcc
STCGAL   = stcgal
RM       = rm -f

SRCS     = 22uartTimer1Modo2Boton.c
OBJS     = $(SRCS:.c=.rel)

CFLAGS   = -mmcs51 --std-c11 --opt-code-size -DFOSC=$(FOSC)

.PHONY: all clean flash monitor

all: $(TARGET).ihx
	@echo "✅ Compilación exitosa: $(TARGET).ihx"

$(TARGET).ihx: $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET).ihx $(OBJS)

%.rel: %.c
	$(CC) $(CFLAGS) -c $< -o $@

flash: all
	@echo "🔌 Flasheando $(MCU) @ $(BAUD) baud en $(PORT)..."
	$(STCGAL) -p $(PORT) -P $(MCU) -b $(BAUD) $(TARGET).ihx

monitor:
	picocom -b 9600 $(PORT)

clean:
	$(RM) *.rel *.lst *.sym *.asm *.lk *.map *.rst *.ihx *.mem
	@echo "🧹 Limpieza terminada"
