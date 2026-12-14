#include <mpi.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Función para inicializar matrices con valores aleatorios entre 1 y 10.
void inicializar_matrices(int *A, int *B, int N) {
    for (int i = 0; i < N * N; i++) {
        A[i] = (rand() % 10) + 1;
        B[i] = (rand() % 10) + 1;
    }
}

// Función que realiza la multiplicación de la porción asignada.
void multiplicar_porcion(int *local_A, int *B, int *local_C, int filas_locales, int N) {
    for (int i = 0; i < filas_locales; i++) {
        for (int j = 0; j < N; j++) {
            local_C[i * N + j] = 0;
            for (int k = 0; k < N; k++) {
                local_C[i * N + j] += local_A[i * N + k] * B[k * N + j];
            }
        }
    }
}

int main(int argc, char** argv) {
    int N = 1024; // Tamaño por defecto
    double start, end;

    MPI_Init(&argc, &argv);
    int world_rank, world_size;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    // Control de argumentos por consola
    if (argc >= 2) {
        N = atoi(argv[1]);
        if (N <= 0 || N % 8 != 0) { 
            if (world_rank == 0) {
                printf("Oye!, el tamaño de la matriz (%d) debe ser mayor a 0 y múltiplo de 8!\n", N);
            }
            MPI_Finalize();
            return 0;
        }
    }

    // Comprobación de divisibilidad para el reparto de carga
    if (N % world_size != 0) {
        if (world_rank == 0) {
            printf("Error: La matriz (%d) no es divisible equitativamente entre los nodos (%d)\n", N, world_size);
        }
        MPI_Finalize();
        return 0;
    }

    int filas_locales = N / world_size;

    // ====================================================================
    // DECLARACIÓN CON MEMORIA DINÁMICA (Heap)
    // Se usa malloc para evitar desbordamientos de pila (Stack Overflow).
    // ====================================================================
    
    // Inicializamos los punteros de las matrices maestras a NULL por seguridad.
    int *A = NULL;
    int *C = NULL;
    
    // Todos los nodos necesitan la matriz B completa y sus porciones locales.
    int *B = (int*)malloc(N * N * sizeof(int));
    int *local_A = (int*)malloc(filas_locales * N * sizeof(int));
    int *local_C = (int*)malloc(filas_locales * N * sizeof(int));

    // Optimización: Solo el nodo 0 (maestro) reserva la memoria gigante para A y C.
    // Esto ahorra muchísima memoria RAM en el clúster.
    if (world_rank == 0) {
        A = (int*)malloc(N * N * sizeof(int));
        C = (int*)malloc(N * N * sizeof(int));
        srand(time(NULL));
        inicializar_matrices(A, B, N);
    }

    // Sincronizamos a todos los nodos antes de empezar el cronómetro
    MPI_Barrier(MPI_COMM_WORLD);
    if (world_rank == 0) {
        start = MPI_Wtime();
    }

    // Repartimos datos: La matriz B va entera a todos, la A se corta en fragmentos
    MPI_Bcast(B, N * N, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Scatter(A, filas_locales * N, MPI_INT, local_A, filas_locales * N, MPI_INT, 0, MPI_COMM_WORLD);

    // Cada nodo calcula su porción
    multiplicar_porcion(local_A, B, local_C, filas_locales, N);

    // El nodo 0 recoge todos los resultados locales y los ensambla en la matriz C
    MPI_Gather(local_C, filas_locales * N, MPI_INT, C, filas_locales * N, MPI_INT, 0, MPI_COMM_WORLD);

    // Detenemos el cronómetro y mostramos resultados
    if (world_rank == 0) {
        end = MPI_Wtime();
        printf("Matriz: %dx%d | Nodos: %d | Tiempo: %f segundos\n", N, N, world_size, end - start);
        
        // El maestro libera las matrices grandes que solo él reservó
        free(A);
        free(C);
    }

    // Todos los nodos liberan la memoria que reservaron en común
    free(B);
    free(local_A);
    free(local_C);

    MPI_Finalize();
    return 0;
}