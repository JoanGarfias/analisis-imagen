/*
Cargar y procesar im�genes BMP de 24bits con C++
http://www.widget-101.com/
Autor: Christiam Mena
*/

#include <stdio.h>
#include <string.h>
#include <thread>
#include <vector>
#include <cstdlib>
#ifdef _OPENMP
#include <omp.h>
#endif
#include "BMP.h"

#include <time.h>
#include <unistd.h>
#include <sys/time.h>


#define NUMH 16

struct stDatos
{
	unsigned char u[16];
	BYTE* gimg;
	int size;
};
typedef struct stDatos STDATOS;

double timeval_diff(struct timeval *a, struct timeval *b)
{
	return	(double)(a->tv_sec + (double)a->tv_usec/1000000) -
		(double)(b->tv_sec + (double)b->tv_usec/1000000);
}


extern "C" void brightness_xmml(unsigned char u[16], BYTE* gimg, int size);


void* hilos(void* arg)
{
    STDATOS* datos = (STDATOS*)arg;

    brightness_xmml(
        datos->u,
        datos->gimg,
        datos->size
    );

    pthread_exit(NULL);
}


int main(int argc, char** argv)
{

	struct timeval t_ini, t_fin;
	double secs;
	unsigned char u[16] = { 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50 };
	int i;

	size_t threadCount = NUMH;
	const char* inputPath = "grande.bmp";

	// Uso: ./bmp [archivo.bmp] [brillo]
	if (argc > 1) {
		inputPath = argv[1];
	}
	if (argc > 2) {
		int brightnessValue = std::atoi(argv[2]);
		for (int i = 0; i < 16; i++) {
			u[i] = static_cast<unsigned char>(brightnessValue);
		}
	}


    pthread_t threads[NUMH];
    STDATOS datos[NUMH];
	BMP bmp(inputPath);

	//gettimeofday(&t_ini, NULL);
	// Procesamiento secuencial
	//bmp.brightness(50);

	// Procesamiento con SIMD + hilos posix
	size_t totalSize = bmp.getImageSize();
	size_t baseSize = totalSize / NUMH;
	size_t offset = 0;
	gettimeofday(&t_ini, NULL);

	for(i=0; i < NUMH; i++) {
		size_t chunkSize = (i + 1 == NUMH) ? (totalSize - offset) : baseSize;
		datos[i].size = static_cast<int>(chunkSize);
		datos[i].gimg = bmp.getImageData() + offset;
		memcpy(datos[i].u, u, 16);
		pthread_create(&threads[i], NULL, hilos, (void*)&datos[i]);
		offset += chunkSize;
	}
	for(i=0; i < NUMH; i++) {
		pthread_join(threads[i], NULL);
	}
	
	//Procesamiento con OpenMP
	//bmp.brightnessOMP(50, NUMH);

	gettimeofday(&t_fin, NULL);
	secs = timeval_diff(&t_fin, &t_ini);
	printf("%lf\n", secs * 1000);

	//bmp.save("blue.bmp");
	bmp.save("brightness.bmp");

	return 0;
}