/*
============================================================================
 Nome        : monitor.c
 Autor(es)   : Jordan Bonfim
 Data        : 31/10/2025
 Descrição   : Implementação do monitor para o problema do Barbeiro Dorminhoco.
               Este arquivo define as funções de controle de concorrência
               utilizando mutex e variáveis de condição (pthread) para 
               sincronizar o barbeiro e os clientes em uma barbearia.
 ============================================================================
*/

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
    pthread_cond_init(&client_cond, NULL); // Initialize client condition variable
    pthread_cond_init(&barber_cond, NULL); // Initialize barber condition variable 
    barber_available = 1;
    tokens = 5;
}

void* barber(void* arg){
    while (1){
        pthread_mutex_lock(&mutex);

        // If there is no clients, barber sleeps...
        while (tokens == 5) { // All chairs available, no clients
            printf("Barbeiro dorme...\n");
            pthread_cond_wait(&barber_cond, &mutex);
        }
        
        //Starting haircut
        barber_available = 0;
        pthread_mutex_unlock(&mutex);

        //Simulate haitcut time
        sleep(2);

        printf("Cliente cortou, vai embora.");
        // Haircut done
        pthread_mutex_lock(&mutex);

        tokens++;
        barber_available = 1;
        printf("Cadeiras livres: %d\n", tokens);
        
        pthread_cond_broadcast(&client_cond);
        pthread_mutex_unlock(&mutex);
    }
    
}

void* client(void* arg){
    pthread_mutex_lock(&mutex);
    
    if (tokens == 0){
        printf("Cliente vai embora, sala cheia.\n"); 
        pthread_mutex_unlock(&mutex);
        return NULL;
    } 
    
    
    tokens--;
    if (tokens == 4) {
        printf("acorda barbeiro...\n"); 
        pthread_cond_signal(&barber_cond);
    }
    printf("Cliente esperando, cadeiras disponiveis: %d\n", tokens);
    while(!barber_available){
        pthread_cond_wait(&client_cond, &mutex);
    }

    //Cliente corta
    
    //Cliente sai
    pthread_mutex_unlock(&mutex);
    return NULL;
}

void destroyMonitor(){
    pthread_mutex_destroy(&mutex);           // Free up mutex 
    pthread_cond_destroy(&client_cond);      // Free client condition variable
    pthread_cond_destroy(&barber_cond);      // Free barber condition variable
}

