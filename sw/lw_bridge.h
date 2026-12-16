/*
 * lw_bridge.h: mapea el puente lightweight en el espacio del proceso.
 *
 *   volatile uint8_t *lw = lw_abrir();      // NULL si falla
 *   REG32(lw, LED_PIO_OFFSET) = 0x1FF;      // escribir un registro
 *   uint32_t sw = REG32(lw, DIPSW_PIO_OFFSET);  // leer un registro
 *   lw_cerrar();
 *
 * Requiere ejecutarse como root (abre /dev/mem).
 * Compilar con -DSIN_VOLATILE quita el volatile de REG32: sirve solo para el
 * experimento de la P1, para ver qué hace el compilador sin él.
 */
#ifndef LW_BRIDGE_H
#define LW_BRIDGE_H

#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>
#include "ghrd_regs.h"

#ifdef SIN_VOLATILE
#define REG32(base, off) (*(uint32_t *)((uint8_t *)(base) + (off)))
#else
#define REG32(base, off) (*(volatile uint32_t *)((volatile uint8_t *)(base) + (off)))
#endif

static int lw_fd = -1;
static void *lw_map = MAP_FAILED;

static inline volatile uint8_t *lw_abrir(void)
{
    /* O_SYNC: el mapeo no pasa por la caché; cada acceso llega al puente */
    lw_fd = open("/dev/mem", O_RDWR | O_SYNC);
    if (lw_fd < 0) {
        perror("open /dev/mem (¿eres root?)");
        return NULL;
    }
    lw_map = mmap(NULL, LW_BRIDGE_SPAN, PROT_READ | PROT_WRITE, MAP_SHARED,
                  lw_fd, (off_t)LW_BRIDGE_BASE);
    if (lw_map == MAP_FAILED) {
        perror("mmap");
        close(lw_fd);
        lw_fd = -1;
        return NULL;
    }
    return (volatile uint8_t *)lw_map;
}

static inline void lw_cerrar(void)
{
    if (lw_map != MAP_FAILED)
        munmap(lw_map, LW_BRIDGE_SPAN);
    if (lw_fd >= 0)
        close(lw_fd);
    lw_map = MAP_FAILED;
    lw_fd = -1;
}

/* Comprueba que la FPGA tenga programado el GHRD del curso. */
static inline int lw_verificar_sysid(volatile uint8_t *lw)
{
    uint32_t id = REG32(lw, SYSID_OFFSET);
    if (id != SYSID_ESPERADO) {
        fprintf(stderr, "sysid = 0x%08X (se esperaba 0x%08X): "
                "programa el .sof del curso por JTAG\n",
                (unsigned)id, (unsigned)SYSID_ESPERADO);
        return 0;
    }
    return 1;
}

#endif
