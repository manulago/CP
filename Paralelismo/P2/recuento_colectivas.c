#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int MPI_BinomialBcast(void *buffer, int count, MPI_Datatype datatype, int root, MPI_Comm comm) {
    int rank, size;
    MPI_Comm_rank(comm, &rank);
    MPI_Comm_size(comm, &size);

    if (root != 0) {
        fprintf(stderr, "Error: Esta implementacion de MPI_BinomialBcast requiere root=0\n");
        return MPI_ERR_ROOT;
    }

    for (int step = 1; step < size; step *= 2) {
        if (rank < step) {
            int dest = rank + step;
            if (dest < size) {
                MPI_Send(buffer, count, datatype, dest, 0, comm);
            }
        } else if (rank >= step && rank < step * 2) {
            int src = rank - step;
            MPI_Recv(buffer, count, datatype, src, 0, comm, MPI_STATUS_IGNORE);
        }
    }
    return MPI_SUCCESS;
}


int MPI_FlattreeColectiva(const void *sendbuf, void *recvbuf, int count, MPI_Datatype datatype, MPI_Op op, int root, MPI_Comm comm) {
    int rank, size;
    MPI_Comm_rank(comm, &rank);
    MPI_Comm_size(comm, &size);

    if (root != 0) {
        fprintf(stderr, "Error: Esta implementacion de MPI_FlattreeColectiva requiere root=0\n");
        return MPI_ERR_ROOT;
    }

    if (datatype != MPI_INT || op != MPI_SUM) {
        fprintf(stderr, "Error: Esta implementacion asume sumas de enteros (MPI_INT, MPI_SUM)\n");
        return MPI_ERR_OP;
    }

    const int *send_data = (const int *)sendbuf;
    int *recv_data = (int *)recvbuf;

    if (rank == root) {
        for (int i = 0; i < count; i++) {
            recv_data[i] = send_data[i];
        }

        int *temp_buf = (int *)malloc(count * sizeof(int));
        if (!temp_buf) return MPI_ERR_OTHER;

        for (int p = 1; p < size; p++) {
            MPI_Recv(temp_buf, count, datatype, p, 1, comm, MPI_STATUS_IGNORE);
            for (int i = 0; i < count; i++) {
                recv_data[i] += temp_buf[i];
            }
        }
        free(temp_buf);
    } else {
        MPI_Send(sendbuf, count, datatype, root, 1, comm);
    }
    return MPI_SUCCESS;
}

int main(int argc, char *argv[]) {
    int rank, size;
    int n;
    char L;
    FILE *tty = NULL;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        tty = fopen("/dev/tty", "r+");
        if (tty != NULL) {
            fprintf(tty, "Introduce el numero de caracteres a generar (n): ");
            fflush(tty);
            if (fscanf(tty, "%d", &n) != 1) n = 0;

            fprintf(tty, "Introduce la letra a buscar (L): ");
            fflush(tty);
            if (fscanf(tty, " %c", &L) != 1) L = 0;
            fclose(tty);
        } else {
            fprintf(stderr, "Introduce el numero de caracteres a generar (n): ");
            fflush(stderr);
            if (scanf("%d", &n) != 1) n = 0;

            fprintf(stderr, "Introduce la letra a buscar (L): ");
            fflush(stderr);
            if (scanf(" %c", &L) != 1) L = 0;
        }
    }

    MPI_BinomialBcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_BinomialBcast(&L, 1, MPI_CHAR, 0, MPI_COMM_WORLD);

    char *data = (char *)malloc(n * sizeof(char));
    if (data == NULL) {
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    for (int i = 0; i < n; i++) {
        data[i] = 'A' + (i % 26);
    }

    int local_count = 0;
    for (int i = rank; i < n; i += size) {
        if (data[i] == L) {
            local_count++;
        }
    }

    free(data);

    int global_count = 0;
    MPI_FlattreeColectiva(&local_count, &global_count, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("La letra '%c' fue encontrada %d veces en el rango de %d caracteres.\n", L, global_count, n);
    }

    MPI_Finalize();
    return 0;
}
