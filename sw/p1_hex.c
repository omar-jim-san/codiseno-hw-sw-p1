/*
 * p1_hex.c: contador decimal 0000-9999 en HEX3..HEX0.
 * Cada 100 ms avanza; con SW0 en alto cuenta hacia atrás. Termina con KEY0.
 *
 * TU PARTE: completa hex_codificar(). El resto ya funciona.
 *
 * Requiere el PIO hex_pio de la P1 (28 bits, salida) en HEX_PIO_OFFSET.
 * ghrd_top.v invierte los bits, así que aquí un 1 enciende el segmento.
 */
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include "lw_bridge.h"

/* Segmentos gfedcba de los dígitos 0-9 (1 = encendido) */
static const uint8_t SEG[10] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

/* Convierte n (0..9999) en los 28 bits de HEX3..HEX0: HEX0 en los bits [6:0]. */
static uint32_t hex_codificar(unsigned n)
{
    uint32_t bits = 0;
    int d;
    for (d = 0; d < 4; d++) {
        bits |= (uint32_t)SEG[n % 10] << (7 * d);
        n /= 10;
    }
    return bits;
}

int main(void)
{
    volatile uint8_t *lw = lw_abrir();
    if (!lw)
        return 1;
    if (!lw_verificar_sysid(lw)) {
        lw_cerrar();
        return 1;
    }

    uint32_t reposo = REG32(lw, BUTTON_PIO_OFFSET) & 0x1;
    unsigned n = 0;

    printf("Contador en HEX3..HEX0 (SW0 = cuenta hacia atrás). KEY0 para salir.\n");
    while ((REG32(lw, BUTTON_PIO_OFFSET) & 0x1) == reposo) {
        REG32(lw, HEX_PIO_OFFSET) = hex_codificar(n);
        if (REG32(lw, DIPSW_PIO_OFFSET) & 0x1)
            n = (n == 0) ? 9999 : n - 1;
        else
            n = (n + 1) % 10000;
        usleep(100000);
    }

    REG32(lw, HEX_PIO_OFFSET) = 0;
    lw_cerrar();
    return 0;
}