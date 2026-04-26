#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mpi.h>

void inicializaCadena(char *cadena, int n) {
    int i;
    for (i = 0; i < n; i++) {
        cadena[i] = 'a' + (i % 26);
    }
}

int main(int argc, char *argv[]) {
    int rank, numprocs;
    int i, n, count = 0, local_count = 0;
    char *cadena = NULL;
    char L;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &numprocs);

    if (rank == 0) {
        if (argc < 3) {
            fprintf(stderr, "Uso: %s <n> <letra>\n", argv[0]);
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        n = atoi(argv[1]);
        L = *argv[2];

        int dest;
        for (dest = 1; dest < numprocs; dest++) {
            MPI_Send(&n, 1, MPI_INT,  dest, 0, MPI_COMM_WORLD);
            MPI_Send(&L, 1, MPI_CHAR, dest, 1, MPI_COMM_WORLD);
        }

        cadena = (char *) malloc(n * sizeof(char));
        if (cadena == NULL) {
            fprintf(stderr, "Error: malloc fallido en proceso 0\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        inicializaCadena(cadena, n);

    } else {
        MPI_Recv(&n, 1, MPI_INT,  0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(&L, 1, MPI_CHAR, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        cadena = (char *) malloc(n * sizeof(char));
        if (cadena == NULL) {
            fprintf(stderr, "Error: malloc fallido en proceso %d\n", rank);
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        inicializaCadena(cadena, n);
    }

    for (i = rank; i < n; i += numprocs) {
        if (cadena[i] == L) {
            local_count++;
        }
    }

    if (rank == 0) {
        count = local_count;

        int src, recv_count;
        for (src = 1; src < numprocs; src++) {
            MPI_Recv(&recv_count, 1, MPI_INT, src, 2, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            count += recv_count;
        }

        printf("El numero de apariciones de la letra %c es %d\n", L, count);

    } else {
        MPI_Send(&local_count, 1, MPI_INT, 0, 2, MPI_COMM_WORLD);
    }

    free(cadena);
    MPI_Finalize();

    return 0;
}
