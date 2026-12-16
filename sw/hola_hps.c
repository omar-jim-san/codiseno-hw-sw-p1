/*
 * hola_hps.c: primer programa para el HPS de la DE1-SoC.
 * Muestra información del sistema y mide la resolución del reloj que se usará
 * para medir latencias en el resto del curso.
 */
#include <stdio.h>
#include <time.h>
#include <sys/utsname.h>
#include <unistd.h>

int main(void)
{
    struct utsname u;
    struct timespec res;

    if (uname(&u) == 0)
        printf("Sistema: %s %s (%s)\n", u.sysname, u.release, u.machine);

    printf("Núcleos en línea: %ld\n", sysconf(_SC_NPROCESSORS_ONLN));

    if (clock_getres(CLOCK_MONOTONIC, &res) == 0)
        printf("Resolución de CLOCK_MONOTONIC: %ld ns\n", res.tv_nsec);

    return 0;
}
