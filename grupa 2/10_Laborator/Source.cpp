#include <iostream>
#include <omp.h>
#include <vector>
using namespace std;

int main() {

	vector<int> valori;
	valori.assign(10000000, 1);
	int suma = 0;

	double tStart = omp_get_wtime();

#pragma omp parallel for reduction(+: suma)
	for (int i = 0; i < valori.size(); i++) {
		suma += valori[i];
	}

	double tFinal = omp_get_wtime();


	printf("\n Suma este %d", suma);
	printf("\n Durata este %f", tFinal - tStart);

	//determinam numarul de numere prime pana la o limita
	const long N = 1e7;
	int nrPrime = 0;
	tStart = omp_get_wtime();
	for (long i = 1; i < N; i+=1) {
		bool estePrim = true;
		for (int j = 2; j*j<= i; j++) {
			if (i % j == 0) {
				estePrim = false;
				break;
			}
		}
		if (estePrim) {
			nrPrime += 1;
		}
	}
	tFinal = omp_get_wtime();
	printf("\n Numere prime: %d", nrPrime);
	printf("\n Durata: %f", tFinal - tStart);

	//varianta paralela
	nrPrime = 0;
	tStart = omp_get_wtime();
#pragma omp parallel for num_threads(8) schedule(dynamic, 1000) reduction(+: nrPrime)
	for (long i = 1; i < N; i+=1) {
		bool estePrim = true;
		for (int j = 2; j * j <= i; j++) {
			if (i % j == 0) {
				estePrim = false;
				break;
			}
		}
		if (estePrim) {
			nrPrime += 1;
		}
	}
	tFinal = omp_get_wtime();
	printf("\n Numere prime: %d", nrPrime);
	printf("\n Durata: %f", tFinal - tStart);
}