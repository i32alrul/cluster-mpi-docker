#include <mpi.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Función para inicializar matrices con valores aleatorios entre 1 y 10.
// Se asume que las matrices están aplanadas en un arreglo unidimensional de tamaño N*N.
void inicializar_matrices(int *A, int *B, int N) {
    for (int i = 0; i < N * N; i++) {
        A[i] = (rand() % 10) + 1;
        B[i] = (rand() % 10) + 1;
    }
}

// Función que realiza la multiplicación de la porción asignada a este nodo.
void multiplicar_porcion(int *local_A, int *B, int *local_C, int filas_locales, int N) {
    for (int i = 0; i < filas_locales; i++) {
        for (int j = 0; j < N; j++) {
            local_C[i * N + j] = 0; // Inicializa el acumulador en 0
            for (int k = 0; k < N; k++) {
                // Producto punto: Fila 'i' de local_A multiplicada por Columna 'j' de B
                local_C[i * N + j] += local_A[i * N + k] * B[k * N + j];
            }
        }
    }
}

int main(int argc, char** argv) {
    int N = 1024; // Tamaño por defecto de la matriz (1024x1024)
    double start, end;

    // Inicialización del entorno MPI
    MPI_Init(&argc, &argv);
    
    int world_rank, world_size;
    // Identificador único del proceso (0 es el nodo maestro)
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    // Número total de procesos (nodos) en ejecución
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    // Control de argumentos por consola (por ejemplo: ./programa 512)
    if (argc >= 2) {
        N = atoi(argv[1]);
        // Se exige que sea múltiplo de 8 por decisión de diseño
        if (N <= 0 || N % 8 != 0) { 
            if (world_rank == 0) {
                printf("Oye!, el tamaño de la matriz (%d) debe ser mayor a 0 y múltiplo de 8!\n", N);
            }
            MPI_Finalize(); // Cierra MPI limpiamente antes de salir
            return 0;
        }
    }

    // Comprobación de divisibilidad para garantizar un reparto de carga exacto
    // Si N no es divisible por world_size, fallará el Scatter/Gather asimétrico.
    if (N % world_size != 0) {
        if (world_rank == 0) {
            printf("Error: La matriz (%d) no es divisible equitativamente entre los nodos (%d)\n", N, world_size);
        }
        MPI_Finalize();
        return 0;
    }

    // Número de filas de la matriz A que procesará cada nodo
    int filas_locales = N / world_size;

    // ====================================================================
    // DECLARACIÓN CON MEMORIA ESTÁTICA (Variable Length Arrays - VLAs)
    // Se reservan en la pila (Stack) del sistema.
    // ====================================================================
    int A[N * N];
    int B[N * N];
    int C[N * N];
    int local_A[filas_locales * N];
    int local_C[filas_locales * N];

    // Solo el nodo maestro (rank 0) se encarga de generar los datos iniciales
    if (world_rank == 0) {
        srand(time(NULL));
        inicializar_matrices(A, B, N);
    }

    // MPI_Barrier obliga a todos los procesos a esperar aquí hasta que todos lleguen.
    // Esto asegura que la medición del tiempo sea precisa y no incluya la inicialización.
    MPI_Barrier(MPI_COMM_WORLD);
    
    if (world_rank == 0) {
        start = MPI_Wtime(); // Inicia el cronómetro en el nodo maestro
    }

    // MPI_Bcast (Broadcast): Envía la matriz B COMPLETA desde el nodo 0 a todos los demás nodos.
    // Todos necesitan la matriz B entera para multiplicar sus filas locales de A.
    MPI_Bcast(B, N * N, MPI_INT, 0, MPI_COMM_WORLD);
    
    // MPI_Scatter: Divide la matriz A en partes iguales y envía una a cada nodo.
    // El nodo 0 reparte pedazos de tamaño 'filas_locales * N' y los guarda en 'local_A'.
    MPI_Scatter(A, filas_locales * N, MPI_INT, local_A, filas_locales * N, MPI_INT, 0, MPI_COMM_WORLD);

    // Cada nodo (incluido el maestro) procesa su fragmento local de A contra B entera.
    multiplicar_porcion(local_A, B, local_C, filas_locales, N);

    // MPI_Gather: Hace lo inverso a Scatter. Recoge todos los arreglos 'local_C' 
    // de cada nodo y los ensambla en orden dentro de la matriz final 'C' en el nodo 0.
    MPI_Gather(local_C, filas_locales * N, MPI_INT, C, filas_locales * N, MPI_INT, 0, MPI_COMM_WORLD);

    // Detenemos el cronómetro y mostramos resultados (solo el nodo maestro tiene la matriz C terminada)
    if (world_rank == 0) {
        end = MPI_Wtime();
        printf("Matriz: %dx%d | Nodos: %d | Tiempo: %f segundos\n", N, N, world_size, end - start);
    }

    // Finalización del entorno MPI. Obligatorio antes de que el programa termine.
    MPI_Finalize();
    return 0;
}