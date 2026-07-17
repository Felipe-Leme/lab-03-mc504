#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "water.h"

void* oxygen_thread(void* arg) {
    usleep((rand() % 500) * 1000); // chegada aleatoria
    
    pthread_mutex_lock(&mutex);
    oxygen_count++;
    print_status(RED "[O] chegou" RESET);
    usleep(300000);

    // espera ter pelo menos 2 H e 1 O (ele mesmo)
    while (hydrogen_count < 2) {
        pthread_cond_wait(&cond_o, &mutex);
    }

    // passa da barreira e faz o bond
    bond("O");
    hydrogen_count -= 2;
    oxygen_count -= 1;
    
    print_status(GREEN "...Formando H2O... [*O*] " RESET);
    usleep(400000);

    // acorda os dois hidrogenios que vão formar a molecula com ele
    pthread_cond_signal(&cond_h);
    pthread_cond_signal(&cond_h);

    pthread_mutex_unlock(&mutex);
    return NULL;
}