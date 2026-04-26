#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <stdint.h>
#include "options.h"
#include "sem.h"

// Estructura compartida
struct {
    sem_t customers;    // Clientes esperando servicio
    sem_t barbers;      // Barberos disponibles
    sem_t mutex_sem;    // Mutex simulado con semáforo
    int waiting_customers;
    int cut_time;
} barber_shop;

// Thread función para barbero
void *barber_thread(void *arg) {
    int barber_id = (intptr_t) arg;
    
    while (1) {
        // Espera a que haya cliente esperando
        sem_p(&barber_shop.customers);
        
        // Obtiene acceso exclusivo
        sem_p(&barber_shop.mutex_sem);
        printf("Barbero %d está cortando cabello\n", barber_id);
        barber_shop.waiting_customers--;
        sem_v(&barber_shop.mutex_sem);
        
        // Realiza el corte
        usleep(barber_shop.cut_time);
        
        // Indica que hay barbero disponible
        sem_v(&barber_shop.barbers);
    }
    
    return NULL;
}

// Thread función para cliente
void *customer_thread(void *arg) {
    int customer_id = (intptr_t) arg;
    
    // Obtiene acceso exclusivo
    sem_p(&barber_shop.mutex_sem);
    printf("Cliente %d llega y espera\n", customer_id);
    barber_shop.waiting_customers++;
    sem_v(&barber_shop.mutex_sem);
    
    // Señala que hay cliente disponible
    sem_v(&barber_shop.customers);
    
    // Espera a que haya barbero disponible
    sem_p(&barber_shop.barbers);
    
    printf("Cliente %d recibe servicio\n", customer_id);
    
    return NULL;
}

int main (int argc, char **argv)
{
    struct options opt;
    pthread_t *barber_threads, *customer_threads;
    
    // Default values for the options
    opt.barbers = 5;
    opt.customers = 1000;
    opt.cut_time  = 3000;

    read_options(argc, argv, &opt);
    
    // Inicializa semáforos
    sem_init(&barber_shop.customers, 0);  // No hay clientes al inicio
    sem_init(&barber_shop.barbers, opt.barbers);  // Todos barberos disponibles
    sem_init(&barber_shop.mutex_sem, 1);  // Mutex binario
    
    barber_shop.waiting_customers = 0;
    barber_shop.cut_time = opt.cut_time;
    
    // Crea threads de barberos
    barber_threads = (pthread_t *) malloc(opt.barbers * sizeof(pthread_t));
    for (int i = 0; i < opt.barbers; i++) {
        pthread_create(&barber_threads[i], NULL, barber_thread, (void *)(intptr_t)i);
    }
    
    // Crea threads de clientes
    customer_threads = (pthread_t *) malloc(opt.customers * sizeof(pthread_t));
    for (int i = 0; i < opt.customers; i++) {
        pthread_create(&customer_threads[i], NULL, customer_thread, (void *)(intptr_t)i);
    }
    
    // Espera a que terminen todos los clientes
    for (int i = 0; i < opt.customers; i++) {
        pthread_join(customer_threads[i], NULL);
    }
    
    printf("\nTodos los clientes han sido atendidos\n");
    
    // Limpia recursos
    free(barber_threads);
    free(customer_threads);
    sem_destroy(&barber_shop.customers);
    sem_destroy(&barber_shop.barbers);
    sem_destroy(&barber_shop.mutex_sem);
    
    exit (0);
}
