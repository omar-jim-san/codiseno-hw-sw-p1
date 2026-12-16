/*
 * p1_latencia.c: mide cuánto cuesta un acceso al puente lightweight.
 *
 * TU PARTE: completa los casos 2, 3 y 4 siguiendo el ejemplo del caso 1.
 *
 * Mide N repeticiones de cuatro casos y reporta el tiempo por acceso:
 *   1. lazo vacío (el costo de la propia medición)
 *   2. lectura de una variable en RAM
 *   3. lectura de un registro de la FPGA (sysid) por el puente
 *   4. escritura a un registro de la FPGA (led_pio) por el puente
 *
 * Compila también con:  make clean && make p1_latencia EXTRA=-DSIN_VOLATILE
 * y compara los resultados.
 */
#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include "lw_bridge.h"

#define N           1000000
#define PUENTE_MHZ  50.0     /* reloj del puente en el GHRD (CLOCK_50) */
#define CPU_MHZ     925.0    /* ajústalo si tu log de arranque indica otra frecuencia */

static double ahora_ns(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1e9 + t.tv_nsec;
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

    volatile uint32_t ram = 0;
    uint32_t acc = 0;
    int i;
    double t0, vacio, rd_ram, rd_lw, wr_lw;

    /* Caso 1: lazo vacío */
    t0 = ahora_ns();
    for (i = 0; i < N; i++)
        __asm__ __volatile__("" ::: "memory");   /* impide que el lazo desaparezca */
    vacio = (ahora_ns() - t0) / N;

    /* Caso 2: N lecturas de la variable ram, acumuladas en acc -> rd_ram */
    t0 = ahora_ns();
    for (i = 0; i < N; i++)
        acc += ram;
    rd_ram = (ahora_ns() - t0) / N;

    /* Caso 3: N lecturas de REG32(lw, SYSID_OFFSET), acumuladas en acc -> rd_lw */
    t0 = ahora_ns();
    for (i = 0; i < N; i++)
        acc += REG32(lw, SYSID_OFFSET);
    rd_lw = (ahora_ns() - t0) / N;

    /* Caso 4: N escrituras a REG32(lw, LED_PIO_OFFSET) -> wr_lw */
    t0 = ahora_ns();
    for (i = 0; i < N; i++)
        REG32(lw, LED_PIO_OFFSET) = (uint32_t)i;
    wr_lw = (ahora_ns() - t0) / N;

    (void)ram;
    REG32(lw, LED_PIO_OFFSET) = 0;
    lw_cerrar();

    printf("Tiempo por acceso (N = %d):\n", N);
    printf("  lazo vacío           %8.1f ns\n", vacio);
    printf("  lectura en RAM       %8.1f ns\n", rd_ram);
    printf("  lectura del puente   %8.1f ns\n", rd_lw);
    printf("  escritura al puente  %8.1f ns\n", wr_lw);
    printf("Lectura del puente sin el lazo: %.1f ns = %.1f ciclos del puente (%.0f MHz)"
           " = %.0f ciclos del CPU (%.0f MHz)\n",
           rd_lw - vacio, (rd_lw - vacio) * PUENTE_MHZ / 1000.0, PUENTE_MHZ,
           (rd_lw - vacio) * CPU_MHZ / 1000.0, CPU_MHZ);
    printf("(acc = %u)\n", (unsigned)acc);   /* usar acc evita que el compilador quite las lecturas */
    return 0;
}