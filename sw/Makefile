# Compilación nativa en la tarjeta (ARM Cortex-A9, Linux).
# Se ejecuta en la tarjeta, normalmente a través de scripts\run_sw.bat:
#   make         compila todos los .c de esta carpeta, un programa por archivo
#   make clean   borra los ejecutables
#   make p1_latencia EXTRA=-DSIN_VOLATILE   compila con opciones extra
#
# El gcc de la imagen del curso es antiguo: no acepta -std=gnu11, por eso se usa gnu99.
# -lrt hace falta en glibc antiguas para clock_gettime(); en las nuevas no estorba.
CC      := gcc
CFLAGS  := -O2 -Wall -Wextra -std=gnu99 -D_FILE_OFFSET_BITS=64 $(EXTRA)
LDLIBS  := -lrt

SRCS    := $(wildcard *.c)
BINS    := $(SRCS:.c=)

.PHONY: all clean
all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

clean:
	rm -f $(BINS)
