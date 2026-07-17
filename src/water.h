#ifndef WATER_H
#define WATER_H

#include <pthread.h>

// cores para o terminal
#define RESET "\033[0m"
#define BLUE "\033[1;34m" // hidrogenio
#define RED "\033[1;31m" // oxigenio
#define GREEN "\033[1;32m" // agua

// variáveis precisam ser compartilhadas entre os arquivos
extern pthread_mutex_t mutex;
extern pthread_cond_t cond_h;
extern pthread_cond_t cond_o;

extern int hydrogen_count;
extern int oxygen_count;

void print_status(const char* acao);
void bond(const char* atomo);

void* oxygen_thread(void* arg);
void* hydrogen_thread(void* arg);

#endif // WATER_H