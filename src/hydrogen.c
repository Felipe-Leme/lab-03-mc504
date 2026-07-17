#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "water.h"

void* hydrogen_thread(void* arg) {
    usleep((rand() % 500) * 1000); // chegada aleatória

    pthread_mutex_lock(&mutex);
    hydrogen_count++;
    print_status(BLUE "[H] chegou" RESET);
    usleep(300000);

    // se houver pelo menos 2 H e 1 O, acorda o oxigenio para iniciar a liberacao
    if (hydrogen_count >= 2 && oxygen_count >= 1) {
        pthread_cond_signal(&cond_o);
    }

    // espera o sinal do oxigenio liberando a barreira
    pthread_cond_wait(&cond_h, &mutex);

    bond("H");
    
    print_status(GREEN "...Formando H2O... [H*H] " RESET);
    usleep(200000);

    pthread_mutex_unlock(&mutex);
    return NULL;
}