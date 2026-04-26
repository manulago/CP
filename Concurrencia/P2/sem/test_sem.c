#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <stdint.h>
#include "sem.h"

sem_t sem;

void *thread_func(void *arg) {
    int id = (intptr_t)arg;
    
    printf("Thread %d: intenta P\n", id);
    sem_p(&sem);
    printf("Thread %d: logró P\n", id);
    
    sleep(1);
    
    printf("Thread %d: hace V\n", id);
    sem_v(&sem);
    
    return NULL;
}

int main() {
    pthread_t threads[3];
    
    printf("=== Test de Semáforos ===\n");
    
    sem_init(&sem, 1);  // Comienza con 1 recurso
    
    // Crea 3 threads
    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)(intptr_t)i);
        usleep(100000);
    }
    
    // Espera a que terminen
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }
    
    sem_destroy(&sem);
    
    printf("\n=== Test completado exitosamente ===\n");
    
    return 0;
}
