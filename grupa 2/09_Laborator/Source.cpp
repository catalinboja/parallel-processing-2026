#include <iostream>
#include <omp.h>
#include <vector>
using namespace std;

int main() {
	//suma elemente vector
	const int N = 20000000;
	vector<int> valori;
	valori.assign(N, 1);

	double tStart = omp_get_wtime();

	//varianta secventiala
	int suma = 0; 
	for (int i = 0; i < N; i++) {
		suma += valori[i];
	}
	double tFinal = omp_get_wtime();
	printf("\n Suma este %d", suma);
	printf("\n Durata: %f", (tFinal - tStart));

	//varianta 1 - pragma omp parallel
	tStart = omp_get_wtime();
	suma = 0;
#pragma omp parallel num_threads(8)
	{
		int id = omp_get_thread_num();
		int nrThreaduri = omp_get_num_threads();
		int chunk = valori.size() / nrThreaduri;
		int indexStart = id * chunk;
		int indexFinal = (id + 1) * chunk;

		for (int i = indexStart; i < indexFinal; i++) {
#pragma omp critical
			suma += valori[i];
		}
	}
	tFinal = omp_get_wtime();
	printf("\n Suma paralela este %d", suma);
	printf("\n Durata: %f", (tFinal - tStart));

	//varianta 2 -  cu omp parallel for
	tStart = omp_get_wtime();
	suma = 0;
#pragma omp parallel shared(suma)
	{
#pragma omp for
		for (int i = 0; i < N; i++) {
#pragma omp critical
			{
				suma += valori[i];
			}
		}
	}
	tFinal = omp_get_wtime();
	printf("\n Suma paralela este %d", suma);
	printf("\n Durata: %f", (tFinal - tStart));

	//varianta 3 - eliminam race conditionul si costul mutexului
	tStart = omp_get_wtime();
	suma = 0;
	int sumaLocala = 0;

#pragma omp parallel shared(suma) private(sumaLocala)
	{
		sumaLocala = 0;
#pragma omp for 
		for (int i = 0; i < N; i++) {
			sumaLocala += valori[i];
		}
		//printf("\n Suma pe thread = %d", sumaLocala);
#pragma omp critical
		{
			suma += sumaLocala;
		}
	}
	tFinal = omp_get_wtime();
	printf("\n Suma paralela este %d", suma);
	printf("\n Durata: %f", (tFinal - tStart));

	//scenariu cu o bariera
	suma = 0;
#pragma omp parallel shared(suma) private(sumaLocala)
	{
		sumaLocala = 0;
#pragma omp for
		for (int i = 0; i < N; i++) {
			sumaLocala += valori[i];
		}
#pragma omp critical
		{
			suma += sumaLocala;
		}
#pragma omp barrier
		float medie = suma / N;
		printf("\n Media este: %f", medie);
	}
}