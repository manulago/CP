#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mpi.h>

void inicializaCadena(char *cadena, int n) {
    int i;
    for (i = 0; i < n; i++) {
        cadena[i] = 'a' + (i % 52); 
    }
}

int MPI_BinomialBcast(void *buffer, int count, MPI_Datatype datatype,
                      int root, MPI_Comm comm) {
    int myrank, numprocs;
    MPI_Comm_rank(comm, &myrank);
    MPI_Comm_size(comm, &numprocs);

    int paso = 1;
    int potencia = 1;
    while (potencia < numprocs) {
        if (myrank < potencia) {
            int destino = myrank + potencia;
            if (destino < numprocs) {
                MPI_Send(buffer, count, datatype, destino, 0, comm);
            }
        } else if (myrank < 2 * potencia) {
            int origen = myrank - potencia;
            MPI_Recv(buffer, count, datatype, origen, 0, comm,
                     MPI_STATUS_IGNORE);
        }

        paso++;
        potencia *= 2;
    }

    return MPI_SUCCESS;
}

int MPI_FlattreeColectiva(void *sendbuf, void *recvbuf, int count,
                          MPI_Datatype datatype, MPI_Op op,
                          int root, MPI_Comm comm) {
    int myrank, numprocs;
    MPI_Comm_rank(comm, &myrank);
    MPI_Comm_size(comm, &numprocs);

    if (myrank == root) {
        int *resultado = (int *)recvbuf;
        int *local     = (int *)sendbuf;
        *resultado = *local;

        int src, recv_count;
        for (src = 1; src < numprocs; src++) {
            MPI_Recv(&recv_count, 1, MPI_INT, src, 0, comm,
                     MPI_STATUS_IGNORE);
            *resultado += recv_count;
        }
    } else {
        MPI_Send(sendbuf, 1, MPI_INT, root, 0, comm);
    }

    return MPI_SUCCESS;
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
    }

    MPI_BinomialBcast(&n, 1, MPI_INT,  0, MPI_COMM_WORLD);
    MPI_BinomialBcast(&L, 1, MPI_CHAR, 0, MPI_COMM_WORLD);

    cadena = (char *) malloc(n * sizeof(char));
    if (cadena == NULL) {
        fprintf(stderr, "Error: malloc fallido en proceso %d\n", rank);
        MPI_Abort(MPI_COMM_WORLD, 1);
    }
    inicializaCadena(cadena, n);

    for (i = rank; i < n; i += numprocs) {
        if (cadena[i] == L) {
            local_count++;
        }
    }

    MPI_FlattreeColectiva(&local_count, &count, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("El numero de apariciones de la letra %c es %d\n", L, count);
    }

    free(cadena);
    MPI_Finalize();

    return 0;
}
