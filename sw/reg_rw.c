/*
 * reg_rw.c: lee o escribe un registro de 32 bits en una dirección física,
 * a través de /dev/mem. Sustituye a devmem, que la imagen del curso no trae.
 *
 * Uso:   ./reg_rw <direccion>            lee
 *        ./reg_rw <direccion> <valor>    escribe
 * Ej.:   ./reg_rw 0xFF210000             sysid del GHRD (debe leer 0xACD51302)
 *        ./reg_rw 0xFF210040 0x1FF       enciende LEDR[9:1]
 *
 * Cuidado: leer una dirección de un puente deshabilitado o sin hardware
 * detrás congela la tarjeta. Si pasa, reiníciala.
 */
#define _FILE_OFFSET_BITS 64
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <direccion> [valor]\n", argv[0]);
        return 1;
    }

    unsigned long addr = strtoul(argv[1], NULL, 0);
    if (addr & 0x3) {
        fprintf(stderr, "La dirección debe estar alineada a 4 bytes\n");
        return 1;
    }

    long page = sysconf(_SC_PAGESIZE);
    unsigned long base = addr & ~((unsigned long)page - 1);
    unsigned long offset = addr - base;

    int fd = open("/dev/mem", O_RDWR | O_SYNC);
    if (fd < 0) {
        perror("open /dev/mem (¿eres root?)");
        return 1;
    }

    void *map = mmap(NULL, page, PROT_READ | PROT_WRITE, MAP_SHARED, fd, (off_t)base);
    if (map == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return 1;
    }

    volatile uint32_t *reg = (volatile uint32_t *)((char *)map + offset);
    if (argc > 2) {
        uint32_t value = (uint32_t)strtoul(argv[2], NULL, 0);
        *reg = value;
        printf("0x%08lX <- 0x%08X\n", addr, (unsigned)value);
    } else {
        printf("0x%08lX = 0x%08X\n", addr, (unsigned)*reg);
    }

    munmap(map, page);
    close(fd);
    return 0;
}
