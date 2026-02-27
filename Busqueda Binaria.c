#include <stdio.h>      // Para printf y scanf
#include <stdlib.h>     // Para rand(), srand(), malloc() y qsort()
#include <time.h>       // Para medir tiempo y seed del random

// Función de comparación para qsort()
int compare(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);   // Ordena de menor a mayor
}

// Función Binary Search
int binary(int arr[], int n, int x) {
    int l = 0, r = n - 1;            // l = límite izquierdo, r = límite derecho

    while (l <= r) {                  // Mientras el espacio de búsqueda no esté vacío
        int m = (l + r) / 2;         // Calcula el índice del elemento del medio
        if (arr[m] == x) return m;   // Si el medio es el buscado, retorna su índice
        else if (arr[m] < x) l = m + 1;  // Si el medio es menor, busca en la mitad derecha
        else r = m - 1;               // Si el medio es mayor, busca en la mitad izquierda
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

        // Ordena el arreglo con qsort() ya que Binary Search requiere orden
        qsort(data, size, sizeof(int), compare);

        printf("\n--- Tamaño %d ---\n", size);
        printf("Arreglo: ");
        printArray(data, size);             // Muestra el arreglo ordenado

        int x;
        printf("Ingresa el número a buscar (0 a %d): ", size);
        scanf("%d", &x);                    // Pide número al usuario

        clock_t start = clock();            // Guarda tiempo de inicio
        int result = binary(data, size, x); // Busca el número en el arreglo
        clock_t end = clock();              // Guarda tiempo de fin

        double elapsed = (double)(end - start) / CLOCKS_PER_SEC;  // Calcula tiempo transcurrido

        if (result != -1)                   // Si el resultado no es -1, fue encontrado
            printf("Elemento %d encontrado en el índice: %d\n", x, result);
        else
            printf("Elemento %d no encontrado en el arreglo\n", x);

        printf("Binary Search size %d: %.8fs\n", size, elapsed);   // Muestra tiempo

        free(data);                         // Libera la memoria reservada
    }

    return 0;
}