/*
 * p1_leds.c: copia los switches SW[9:1] a los LEDs LEDR[9:1] desde Linux.
 * Termina al presionar KEY0.
 *
 * Todo pasa por el puente lightweight: el hardware no conecta los switches
 * con los LEDs; lo hace este programa, leyendo un PIO y escribiendo otro.
 */
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include "lw_bridge.h"

int main(void)
{
    volatile uint8_t *lw = lw_abrir();
    if (!lw)
        return 1;
    if (!lw_verificar_sysid(lw)) {
        lw_cerrar();
        return 1;
    }

    /* Los botones de la DE1-SoC son activos en bajo: se guarda el valor en
       reposo y se sale cuando KEY0 cambia. */
    uint32_t reposo = REG32(lw, BUTTON_PIO_OFFSET) & 0x1;

    printf("Copiando SW[9:1] a LEDR[9:1]. Presiona KEY0 para salir.\n");
    while ((REG32(lw, BUTTON_PIO_OFFSET) & 0x1) == reposo) {
        uint32_t sw = REG32(lw, DIPSW_PIO_OFFSET);
        REG32(lw, LED_PIO_OFFSET) = (sw >> 1) & 0x1FF;   /* bit 0 del PIO = LEDR[1] */
        usleep(1000);                                     /* 1 ms: no ocupar el CPU al 100 % */
    }

    REG32(lw, LED_PIO_OFFSET) = 0;
    lw_cerrar();
    printf("Listo.\n");
    return 0;
}
