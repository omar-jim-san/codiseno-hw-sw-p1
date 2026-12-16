/*
 * ghrd_regs.h: direcciones del GHRD del curso (soc_system) vistas desde el HPS.
 *
 * Dirección física = base del puente + offset de Platform Designer.
 * Los offsets se leen en Platform Designer, pestaña "Address Map",
 * columna h2f_lw_axi_master. Si cambias el sistema, actualiza este archivo.
 */
#ifndef GHRD_REGS_H
#define GHRD_REGS_H

/* Puente lightweight HPS->FPGA */
#define LW_BRIDGE_BASE      0xFF200000u
#define LW_BRIDGE_SPAN      0x00200000u   /* 2 MB */

/* Periféricos del GHRD (offsets en el puente lightweight) */
#define SYSID_OFFSET        0x00010000u   /* identificador del diseño */
#define LED_PIO_OFFSET      0x00010040u   /* salida: LEDR[9:1] en los bits [8:0] */
#define DIPSW_PIO_OFFSET    0x00010080u   /* entrada: SW[9:0] */
#define BUTTON_PIO_OFFSET   0x000100C0u   /* entrada: KEY[3:0] con antirrebote */

/* Periférico agregado en la práctica P1: verifica su offset en Address Map */
#define HEX_PIO_OFFSET      0x00010100u   /* salida: HEX3..HEX0, 7 bits por display */

#define SYSID_ESPERADO      0xACD51302u

/* Registros de un PIO de Altera (offset en bytes desde la base del PIO) */
#define PIO_DATA            0x0u
#define PIO_DIRECTION       0x4u
#define PIO_IRQ_MASK        0x8u
#define PIO_EDGE_CAPTURE    0xCu

#endif
