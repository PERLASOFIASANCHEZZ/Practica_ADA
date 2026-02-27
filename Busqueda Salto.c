#include <stdio.h>      // Para printf y scanf
#include <stdlib.h>     // Para rand(), srand(), malloc() y qsort()
#include <math.h>       // Para sqrt()
#include <time.h>       // Para medir tiempo y seed del random

// Función de comparación para qsort()
int compare(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);        // Ordena de menor a mayor
}

// Función auxiliar para obtener el mínimo entre dos números
int min(int a, int b) {
    return (a < b) ? a : b;               // Retorna el menor de los dos
}

// Función Jump Search
int jump_search(int arr[], int n, int x) {
    int step = (int)sqrt(n);              // Tamaño del salto: raíz cuadrada de n
    int prev = 0;                         // Guarda la posición anterior al salto

    while (arr[min(step, n) - 1] < x) {  // Salta bloques mientras el último elemento del bloque sea menor que x
        prev = step;                      // Actualiza la posición anterior
        step += (int)sqrt(n);             // Avanza al siguiente bloque
        if (prev >= n) return -1;         // Si se pasó del arreglo, el elemento no existe
    }

    for (int i = prev; i < min(step, n); i++) {  // Búsqueda lineal dentro del bloque encontrado
        if (arr[i] == x) return i;               // Si encuentra el elemento, retorna su índice
    }
    return -1;                                   // Si no lo encuentra, retorna -1
}

// Función para imprimir el arreglo
void printArray(int arr[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) printf(", ");      // Agrega coma entre elementos
    }
    printf("]\n");
}

int main() {
    int sizes[] = {10, 100, 1000};        // Lista de tamaños a probar
    int numSizes = 3;                     // Cantidad de tamaños

    srand(time(NULL));                    // Inicializa la semilla del random con el tiempo actual

    for (int s = 0; s < numSizes; s++) {
        int size = sizes[s];

        // Reserva memoria dinámica para el arreglo
        int *data = (int *)malloc(size * sizeof(int));

        // Genera arreglo aleatorio de 'size' elementos
        for (int i = 0; i < size; i++) {
            data[i] = rand() % (size + 1);  // Número aleatorio entre 0 y size
        }

        // Ordena el arreglo con qsort() ya que Jump Search requiere orden
        qsort(data, size, sizeof(int), compare);

        printf("\n--- Tamaño %d ---\n", size);
        printf("Arreglo: ");
        printArray(data, size);             // Muestra el arreglo ordenado

        int x;
        printf("Ingresa el número a buscar (0 a %d): ", size);
        scanf("%d", &x);                    // Pide número al usuario

        clock_t start = clock();                   // Guarda tiempo de inicio
        int result = jump_search(data, size, x);   // Busca el número en el arreglo
        clock_t end = clock();                     // Guarda tiempo de fin

        double elapsed = (double)(end - start) / CLOCKS_PER_SEC;  // Calcula tiempo transcurrido

        if (result != -1)                   // Si el resultado no es -1, fue encontrado
            printf("Elemento %d encontrado en el índice: %d\n", x, result);
        else
            printf("Elemento %d no encontrado en el arreglo\n", x);

        printf("Jump Search size %d: %.8fs\n", size, elapsed);     // Muestra tiempo

        free(data);                         // Libera la memoria reservada
    }

    return 0;
}