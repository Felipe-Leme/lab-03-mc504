#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include "water.h"

// definicao real das variaveis globais
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_h = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_o = PTHREAD_COND_INITIALIZER;

int hydrogen_count = 0;
int oxygen_count = 0;

// funcao visual que mostra o estado atual da fila
void print_status(const char* action) {
    printf("\r\033[K"); // Limpa a linha atual
    
    printf("[Fila] ");
    for(int i = 0; i < oxygen_count; i++)
        printf(RED "[O] " RESET);
    for(int i = 0; i < hydrogen_count; i++)
        printf(BLUE "[H] " RESET);
    printf(" | %s", action);
    fflush(stdout);
}

void bond(const char* atom) {
    // invocado quando a barreira foi vencida
}

int main() {
    srand(time(NULL));

    int num_moleculas = 16;
    int t_oxigenio = num_moleculas;
    int t_hidrogenio = num_moleculas * 2;
    int total_threads = t_oxigenio + t_hidrogenio;
    
    pthread_t threads[total_threads];
    int t_count = 0;

    printf("+-+ Simulador de Ligacao Quimica [H2O] +-+\n");
    printf("Legenda: " RED "[O] (Oxigênio)" RESET " | " BLUE "[H] (Hidrogênio)" RESET "\n\n");

    // criacao misturada das threads
    for (int i = 0; i < num_moleculas; i++) {
        pthread_create(&threads[t_count++], NULL, oxygen_thread, NULL);
        pthread_create(&threads[t_count++], NULL, hydrogen_thread, NULL);
        pthread_create(&threads[t_count++], NULL, hydrogen_thread, NULL);
    }

    // espera todas terminarem
    for (int i = 0; i < total_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\n\n" GREEN "!Todas as moléculas foram formadas!" RESET "\n");
    return 0;
}