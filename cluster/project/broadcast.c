#include <mpi.h>
#include <stdlib.h>
#include <stdio.h>


int main(int argc, char** argv) {
    MPI_Init(NULL, NULL);
    int world_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    int world_size;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    int *number;
    number = (int*)malloc(10 * sizeof(int));

    if (world_rank == 0) {
        // Estoy pensando en el numero 7
        for(int i = 0; i < 10; i++) {
            number[i] = 7;
        }
    }
    MPI_Bcast(number, 10, MPI_INT, 0, MPI_COMM_WORLD);

    if(world_rank != 0) {
        printf("Soy el nodo %d, el nodo 0 pensó en el numero %d\n", world_rank, number[0]);
    }
    free(number);

    MPI_Finalize();
    return 0;
}