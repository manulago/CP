#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include "rw_mutex.h"

rw_mutex_t mutex;

void *reader_thread(void *arg) {
    int id = (intptr_t)arg;
    
    printf("Lector %d: intenta acceder...\n", id);
    rw_mutex_readlock(&mutex);
    printf("Lector %d: está leyendo\n", id);
    
    sleep(1);
    
    printf("Lector %d: termina lectura\n", id);
    rw_mutex_readunlock(&mutex);
    
    return NULL;
}

void *writer_thread(void *arg) {
    int id = (intptr_t)arg;
    
    printf("Escritor %d: intenta acceder...\n", id);
    rw_mutex_writelock(&mutex);
    printf("Escritor %d: está escribiendo\n", id);
    
    sleep(1);
    
    printf("Escritor %d: termina escritura\n", id);
    rw_mutex_writeunlock(&mutex);
    
    return NULL;
}

int main() {
    pthread_t threads[5];
    
    printf("=== Test de Mutex Read/Write ===\n");
    
    rw_mutex_init(&mutex);
    
    // Crea 5 threads: 3 lectores y 2 escritores
    printf("\n--- Fase 1: 3 lectores simultáneamente ---\n");
    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, reader_thread, (void *)(intptr_t)i);
    }
    
    sleep(2);
    
    printf("\n--- Fase 2: 2 escritores (deben esperar) ---\n");
    for (int i = 0; i < 2; i++) {
        pthread_create(&threads[3 + i], NULL, writer_thread, (void *)(intptr_t)i);
    }
    
    // Espera a que terminen
    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }
    
    rw_mutex_destroy(&mutex);
    
    printf("\n=== Test completado exitosamente ===\n");
    
    return 0;
}
