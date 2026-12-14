#include <mpi.h>
#include <stdlib.h>
#include <stdio.h>


int main(int argc, char** argv) {

    int *number;
    int *localNumber;
    int vectorSize = 16;
    double start, end;

    MPI_Init(NULL, NULL);
    int world_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    int world_size;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    if(argc < 2){
        printf("Oye!, dime el tamaño del vector\n");
        MPI_Finalize();
        return 0;
    }
    else{
        vectorSize = atoi(argv[1]);
        if(vectorSize <= 0 || vectorSize > 1024){
            printf("Oye!, el tamaño del vector (%d) no nos vale! \n", vectorSize);
            MPI_Finalize();
            return 0;
        }
    }


    if(vectorSize % world_size !=0 || world_size > vectorSize) {
        printf("Indivisible\n");
        MPI_Finalize();
        return 0;
    }

    int count = vectorSize/world_size;

    number = (int*)malloc(vectorSize * sizeof(int));
    localNumber = (int*)malloc(count * sizeof(int));

    if(world_rank == 0) {
        for(int i = 0; i < vectorSize; i++) {
            number[i] = i;
        }    
        start = MPI_Wtime();

    }

    MPI_Scatter(number, count, MPI_INT, localNumber, count, MPI_INT, 0, MPI_COMM_WORLD);
    if(world_rank == 1){
        printf("Soy el nodo 1 y he recibido %d, los numeros que recibi son: ", count);
    }
    for(int j = 0; j < count; j++) {

        if(world_rank == 1){
            printf("%d => ", localNumber[j]);
        }
        localNumber[j] = localNumber[j]*2;

        if(world_rank == 1) {
            if(j == (count-1)){
                printf("%d\n", localNumber[j]);
            }
            else{
                printf("%d ", localNumber[j]);
            }

        }
    }


    MPI_Gather(localNumber, count, MPI_INT, number, count, MPI_INT, 0, MPI_COMM_WORLD);
    if(world_rank == 0) {
        end = MPI_Wtime();
        printf("Soy el nodo %d, los numeros que recibi son: ", world_rank);
        for(int k = 0; k < vectorSize; k++) {
            if(k < (vectorSize-1)){
                printf("%d ", number[k]);
            }
            else{
                printf("%d\n", number[k]);
            }
        }
        printf("Hemos tardado %f segundos\n", end-start);
    }

    
    free(number);
    free(localNumber);
      

    MPI_Finalize();
    return 0;
}