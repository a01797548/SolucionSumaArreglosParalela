#include <iostream>
#include <omp.h>
#include <cstdlib>   // rand, srand
#include <ctime>     // time

using namespace std;

int main() {
    const int N = 1000;   // tamaño del arreglo (puedes subirlo a 1e6 si quieres)
    int A[N], B[N], R[N];

    // Semilla aleatoria
    srand((unsigned)time(NULL));

    // Llenar arreglos A y B
    for (int i = 0; i < N; i++) {
        A[i] = rand() % 100;
        B[i] = rand() % 100;
        R[i] = 0;
    }

    // Pedir número de hilos
    int nHilos;
    cout << "Cuantos hilos quieres trabajar: ";
    cin >> nHilos;

#ifdef _OPENMP
    omp_set_num_threads(nHilos);
#endif

    double start = omp_get_wtime();

    int num_threads_used = 1;

    // Región paralela + for paralelo
#pragma omp parallel
    {
#pragma omp single
        {
            num_threads_used = omp_get_num_threads();
        }

#pragma omp for
        for (int i = 0; i < N; i++) {
            R[i] = A[i] + B[i];
        }
    }

    double end = omp_get_wtime();

    // Validación
    bool ok = true;
    for (int i = 0; i < N; i++) {
        if (R[i] != A[i] + B[i]) {
            ok = false;
            break;
        }
    }

    cout << "\nThreads usados: " << num_threads_used << "\n";
    cout << "Validacion: " << (ok ? "OK" : "ERROR") << "\n\n";

    // Mostrar primeros 10 valores para comprobar
    cout << "Verificando resultados (primeros 10 elementos):\n";
    for (int i = 0; i < 10; i++) {
        cout << "A[" << i << "] = " << A[i]
            << "  B[" << i << "] = " << B[i]
            << "  R[" << i << "] = " << R[i] << "\n";
    }

    cout << "\nTiempo de ejecucion: " << (end - start) << " segundos\n";
    return 0;
}
