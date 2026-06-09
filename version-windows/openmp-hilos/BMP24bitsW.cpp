/*
Cargar y procesar imágenes BMP de 24bits con C++
http://www.widget-101.com/
Autor: Christiam Mena
*/

#include <stdio.h>
#include <windows.h>
#include "BMP.h"
#include <omp.h>

int main(int argc, char** argv)
{
    LARGE_INTEGER frecuencia;
    LARGE_INTEGER inicio, fin;

    QueryPerformanceFrequency(&frecuencia);
    omp_set_num_threads(16);

    double suma = 0.0;

    for (int i = 1; i <= 100; i++)
    {
        BMP bmp("nature_muygrande.bmp");

        QueryPerformanceCounter(&inicio);

        bmp.brightness(50);

        QueryPerformanceCounter(&fin);

        double tiempo_ms = (double)(fin.QuadPart - inicio.QuadPart) * 1000.0 / frecuencia.QuadPart;

        suma += tiempo_ms;

        printf("Ejecucion %d: %.6f ms\n", i, tiempo_ms);
    }

    double promedio = suma / 100.0;

    BMP bmpFinal("nature_muygrande.bmp");
    bmpFinal.brightness(50);
    bmpFinal.save("brillo_muygrande.bmp");

    printf("\nTiempo promedio: %.6f ms\n", promedio);
    printf("Imagen final guardada como brillo_muygrande.bmp\n");

    getchar();
    return 0;
}