#include <pthread.h>

struct sem_t {
    pthread_mutex_t lock;
    pthread_cond_t cond;
    int value;
};

#include "sem.h"

int sem_init(sem_t *s, int value) {
    if (pthread_mutex_init(&s->lock, NULL) != 0) {
        return -1;
    }
    if (pthread_cond_init(&s->cond, NULL) != 0) {
        pthread_mutex_destroy(&s->lock);
        return -1;
    }
    
    s->value = value;
    return 0;
}

int sem_destroy(sem_t *s) {
    pthread_cond_destroy(&s->cond);
    return pthread_mutex_destroy(&s->lock);
}

int sem_p(sem_t *s) {
    pthread_mutex_lock(&s->lock);
    
    // Espera mientras el valor sea 0
    while (s->value == 0) {
        pthread_cond_wait(&s->cond, &s->lock);
    }
    
    // Decrementa el semáforo
    s->value--;
    
    pthread_mutex_unlock(&s->lock);
    return 0;
}

int sem_v(sem_t *s) {
    pthread_mutex_lock(&s->lock);
    
    // Incrementa el semáforo
    s->value++;
    
    // Despierta a un thread esperando
    pthread_cond_signal(&s->cond);
    
    pthread_mutex_unlock(&s->lock);
    return 0;
}

int sem_tryp(sem_t *s) { // 0 on sucess, -1 if already locked
    if (pthread_mutex_trylock(&s->lock) != 0) {
        return -1;
    }
    
    // Solo logra decrementar si el valor es > 0
    if (s->value == 0) {
        pthread_mutex_unlock(&s->lock);
        return -1;
    }
    
    s->value--;
    pthread_mutex_unlock(&s->lock);
    return 0;
}
