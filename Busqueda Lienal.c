#include <stdio.h>      // Para printf y scanf
#include <stdlib.h>     // Para rand(), srand() y malloc()
#include <time.h>       // Para medir tiempo y seed del random

// Función Linear Search
int linear(int arr[], int n, int x) {
    for (int i = 0; i < n; i++) {     // Recorre el arreglo elemento por elemento
        if (arr[i] == x) return i;    // Si encuentra el valor, retorna su índice
    }
    return -1;                        // Si no lo encuentra, retorna -1
}

// Función para imprimir el arreglo
void printArray(int arr[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) printf(", ");  // Agrega coma entre elementos
    }
    printf("]\n");
}

int main() {
    int sizes[] = {10, 100, 1000};    // Lista de tamaños a probar
    int numSizes = 3;                 // Cantidad de tamaños

    srand(time(NULL));                // Inicializa la semilla del random con el tiempo actual

    for (int s = 0; s < numSizes; s++) {
        int size = sizes[s];

        // Reserva memoria dinámica para el arreglo
        int *data = (int *)malloc(size * sizeof(int));

        // Genera arreglo aleatorio de 'size' elementos
        for (int i = 0; i < size; i++) {
            data[i] = rand() % (size + 1);  // Número aleatorio entre 0 y size
        }

        printf("\n--- Tamaño %d ---\n", size);
        printf("Arreglo: ");
        printArray(data, size);             // Muestra el arreglo

        int x;
        printf("Ingresa el número a buscar (0 a %d): ", size);
        scanf("%d", &x);                    // Pide número al usuario
                                            // &x pasa la dirección de memoria de x

        clock_t start = clock();            // Guarda tiempo de inicio
        int result = linear(data, size, x); // Busca el número en el arreglo
        clock_t end = clock();              // Guarda tiempo de fin

        double elapsed = (double)(end - start) / CLOCKS_PER_SEC;  // Calcula tiempo transcurrido

        if (result != -1)                   // Si el resultado no es -1, fue encontrado
            printf("Elemento %d encontrado en el índice: %d\n", x, result);
        else
            printf("Elemento %d no encontrado en el arreglo\n", x);

        printf("Linear Search size %d: %.5fs\n", size, elapsed);   // Muestra tiempo

        free(data);                         // Libera la memoria reservada
    }

    return 0;
}