#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include "rec_mutex.h"

rec_mutex_t mutex;

void *thread_func(void *arg) {
    int id = (intptr_t)arg;
    
    printf("Thread %d: intenta bloquear...\n", id);
    rec_mutex_lock(&mutex);
    printf("Thread %d: obtuvo el bloqueo (primer lock)\n", id);
    
    // Intenta obtener el bloqueo recursivamente
    printf("Thread %d: intenta bloquear recursivamente...\n", id);
    rec_mutex_lock(&mutex);
    printf("Thread %d: obtuvo el bloqueo recursivo (segundo lock)\n", id);
    
    sleep(1);
    
    printf("Thread %d: libera el segundo bloqueo\n", id);
    rec_mutex_unlock(&mutex);
    
    printf("Thread %d: libera el primer bloqueo\n", id);
    rec_mutex_unlock(&mutex);
    
    printf("Thread %d: mutex completamente liberado\n", id);
    
    return NULL;
}

int main() {
    pthread_t threads[3];
    
    printf("=== Test de Mutex Recursivo ===\n");
    
    rec_mutex_init(&mutex);
    
    // Crea 3 threads
    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)(intptr_t)i);
    }
    
    // Espera a que terminen
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }
    
    rec_mutex_destroy(&mutex);
    
    printf("\n=== Test completado exitosamente ===\n");
    
    return 0;
}
