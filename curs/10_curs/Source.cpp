#include <iostream>
#include <omp.h>

int main() {

	int vb = 0;

	//multiplicare efort pe 4 thread-uri
#pragma omp parallel num_threads(4)
	for (int i = 0; i < 100; i++) {
		vb += 10;
	}

	//work-sharing partajare a efortului
#pragma omp parallel num_threads(4)
#pragma omp for
	for (int i = 0; i < 100; i++) {
		vb += 10;
	}

	int contor = 0;
	const int N = 100000;



	double tStart = omp_get_wtime();
	for (int k = 0; k < 1000; k++)
#pragma omp parallel for 
		for (int i = 0; i < N; i++) {
			contor += 1;
		}
	double tFinal = omp_get_wtime();

	printf("\n Contor = %d", contor);
	printf("\n Durata: %f", tFinal - tStart);
	
	contor = 0;
	tStart = omp_get_wtime();
#pragma omp parallel 
	for (int k = 0; k < 1000; k++)
#pragma omp for
		for (int i = 0; i < N; i++) {
			contor += 1;
		}
	tFinal = omp_get_wtime();

	printf("\n Contor = %d", contor);
	printf("\n Durata: %f", tFinal - tStart);
}