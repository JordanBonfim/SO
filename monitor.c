#include "resource_monitor.h"
#include <unistd.h>
/* --- concurrency controls --- */
pthread_mutex_t mutex;
pthread_cond_t client_cond, barber_cond;

/* --- resource --- */
int barber_available;   // 1 true, 0 false
int tokens;

void initMonitor(){
    // Initialize the mutex and condition variables
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&client_cond, NULL); /* Initialize consumer condition variable */
    pthread_cond_init(&barber_cond, NULL); /* Initialize consumer condition variable */

    barber_available = 1;
    tokens = 5;
}

void* barber(void* arg){

    while (1){
        pthread_mutex_lock(&mutex);

        // Se não há clientes, barbeiro dorme
        while (tokens == 5) { // All chairs available, no clients
            printf("Barbeiro dorme...\n");
            pthread_cond_wait(&barber_cond, &mutex);
        }

        //Começo do corte
        barber_available = 0;

        pthread_mutex_unlock(&mutex);

        //Simula corte
        sleep(2);

        // Terminou o corte
        pthread_mutex_lock(&mutex);

        barber_available = 1;

        pthread_cond_signal(&client_cond);
        pthread_mutex_unlock(&mutex);
    }
    
}

void* client(void* arg){
    pthread_mutex_lock(&mutex);
    
    if (tokens == 0){
        printf("Cliente vai embora, sala cheia."); 
        pthread_mutex_unlock(&mutex);
        return NULL;
    } 
    if (tokens == 5) pthread_cond_signal(&barber_cond);
    
    tokens--;


    while(!barber_available){
        printf("Cliente esperando...");
        pthread_cond_wait(&client_cond, &mutex);
    }

    //Cliente corta
    
    tokens++;

    //Cliente sai
    pthread_mutex_unlock(&mutex);
    return NULL;
}

void destroyMonitor(){
    // Cleanup -- would happen automatically at end of program
    pthread_mutex_destroy(&mutex); /* Free up mutex */
    pthread_cond_destroy(&client_cond);      /* Free up consumer condition variable */
    pthread_cond_destroy(&barber_cond);      /* Free up consumer condition variable */
}

