/*
 * p1_hex16.c: contador hexadecimal 0000-FFFF en HEX3..HEX0.
 * Cada 100 ms avanza; con SW0 en alto cuenta hacia atrás. Termina con KEY0.
 *
 * Variante de p1_hex.c: cada display muestra un nibble (4 bits) de n,
 * así que el número completo cabe en 16 bits.
 *
 * Requiere el PIO hex_pio de la P1 (28 bits, salida) en HEX_PIO_OFFSET.
 * ghrd_top.v invierte los bits, así que aquí un 1 enciende el segmento.
 */
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include "lw_bridge.h"

/* Segmentos gfedcba de los dígitos 0-F (1 = encendido).
   Las letras b y d van en minúscula para no confundirlas con 8 y 0. */
static const uint8_t SEG[16] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07,   /* 0 1 2 3 4 5 6 7 */
    0x7F, 0x6F, 0x77, 0x7C, 0x39, 0x5E, 0x79, 0x71    /* 8 9 A b C d E F */
};

/* Convierte n (0..0xFFFF) en los 28 bits de HEX3..HEX0: HEX0 en los bits [6:0]. */
static uint32_t hex_codificar(unsigned n)
{
    uint32_t bits = 0;
    int d;
    for (d = 0; d < 4; d++) {
        bits |= (uint32_t)SEG[n & 0xF] << (7 * d);   /* nibble bajo al display d */
        n >>= 4;                                     /* siguiente nibble */
    }
    return bits;
}

#ifndef PRUEBA_PC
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

    printf("Contador hexadecimal en HEX3..HEX0 (SW0 = cuenta hacia atrás). KEY0 para salir.\n");
    while ((REG32(lw, BUTTON_PIO_OFFSET) & 0x1) == reposo) {
        REG32(lw, HEX_PIO_OFFSET) = hex_codificar(n);
        if (REG32(lw, DIPSW_PIO_OFFSET) & 0x1)
            n = (n - 1) & 0xFFFF;     /* de 0000 pasa a FFFF */
        else
            n = (n + 1) & 0xFFFF;     /* de FFFF pasa a 0000 */
        usleep(100000);
    }

    REG32(lw, HEX_PIO_OFFSET) = 0;
    lw_cerrar();
    return 0;
}
#else
int main(void)
{
    unsigned v[] = { 0x0000, 0x0042, 0x1234, 0xBEEF, 0xFFFF };
    unsigned i;
    for (i = 0; i < sizeof v / sizeof v[0]; i++)
        printf("%04X -> 0x%08X\n", v[i], (unsigned)hex_codificar(v[i]));
    return 0;
}
#endif
