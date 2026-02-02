#include <iostream>
#include <vector>
#include <omp.h>    // Librería esencial para OpenMP
#include <ctime>    // Para generar números aleatorios

#define N 1000      // Cantidad de elementos
#define chunk 100   // Tamaño de los pedazos de datos para cada hilo
#define mostrar 10  // Cantidad de elementos a imprimir para comprobar

void imprimirArreglo(float* arreglo, int cantidad);

int main() {
    std::cout << "Suma de arreglos en paralelo con OpenMP\n";

    float arregloA[N], arregloB[N], arregloR[N];
    int i;

    // Inicializar arreglos con valores aleatorios
    srand(time(NULL));
    for (i = 0; i < N; i++) {
        arregloA[i] = static_cast<float>(rand() % 100);
        arregloB[i] = static_cast<float>(rand() % 100);
    }

    // --- BLOQUE PARALELO ---
    // schedule(static, chunk) reparte los elementos en bloques de 100 por hilo
#pragma omp parallel for \
    shared(arregloA, arregloB, arregloR) private(i) \
    schedule(static, chunk)
    for (i = 0; i < N; i++) {
        arregloR[i] = arregloA[i] + arregloB[i];
    }

    // Comprobación de resultados
    std::cout << "Imprimiendo los primeros " << mostrar << " elementos:\n";
    std::cout << "Arreglo A: "; imprimirArreglo(arregloA, mostrar);
    std::cout << "Arreglo B: "; imprimirArreglo(arregloB, mostrar);
    std::cout << "Resultado: "; imprimirArreglo(arregloR, mostrar);

    return 0;
}

void imprimirArreglo(float* arreglo, int cantidad) {
    for (int i = 0; i < cantidad; i++) {
        std::cout << arreglo[i] << (i == cantidad - 1 ? "" : " - ");
    }
    std::cout << std::endl;
}