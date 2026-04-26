#include <pthread.h>
#include <sched.h>

struct rec_mutex_t {
    pthread_mutex_t lock;
    pthread_t owner;
    int count;
};

#include "rec_mutex.h"

int rec_mutex_init(rec_mutex_t *m) {
    if (pthread_mutex_init(&m->lock, NULL) != 0) {
        return -1;
    }
    m->owner = (pthread_t) -1;
    m->count = 0;
    return 0;
}

int rec_mutex_destroy(rec_mutex_t *m) {
    return pthread_mutex_destroy(&m->lock);
}

int rec_mutex_lock(rec_mutex_t *m) {
    pthread_t self = pthread_self();
    
    pthread_mutex_lock(&m->lock);
    
    // Si el thread actual es el propietario, solo incrementa el contador
    if (pthread_equal(m->owner, self)) {
        m->count++;
        pthread_mutex_unlock(&m->lock);
        return 0;
    }
    
    // Si no es el propietario, espera a que se libere
    while (m->count > 0) {
        pthread_mutex_unlock(&m->lock);
        // Pequeño delay para dar oportunidad a otros threads
        sched_yield();
        pthread_mutex_lock(&m->lock);
    }
    
    // Ahora es propietario
    m->owner = self;
    m->count = 1;
    pthread_mutex_unlock(&m->lock);
    return 0;
}

int rec_mutex_unlock(rec_mutex_t *m) {
    pthread_mutex_lock(&m->lock);
    
    pthread_t self = pthread_self();
    if (!pthread_equal(m->owner, self)) {
        pthread_mutex_unlock(&m->lock);
        return -1;  // Error: no es el propietario
    }
    
    m->count--;
    if (m->count == 0) {
        m->owner = (pthread_t) -1;
    }
    
    pthread_mutex_unlock(&m->lock);
    return 0;
}

int rec_mutex_trylock(rec_mutex_t *m) {
    pthread_t self = pthread_self();
    
    if (pthread_mutex_trylock(&m->lock) != 0) {
        return -1;
    }
    
    // Si el thread actual es el propietario, solo incrementa el contador
    if (pthread_equal(m->owner, self)) {
        m->count++;
        pthread_mutex_unlock(&m->lock);
        return 0;
    }
    
    // Si está bloqueado, no puede adquirirlo
    if (m->count > 0) {
        pthread_mutex_unlock(&m->lock);
        return -1;
    }
    
    // Ahora es propietario
    m->owner = self;
    m->count = 1;
    pthread_mutex_unlock(&m->lock);
    return 0;
}
