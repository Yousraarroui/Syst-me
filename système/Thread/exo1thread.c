#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>

#define NB_THREADS_MAX 2

void erreur(char *msg, int codeRet){
    perror(msg);
    exit(codeRet);
}

void* genererValeur(void* arg){
    int num = *(int*)arg;
    int* val = malloc(sizeof(int)); // pour retourner une valeur
    if (!val) erreur("malloc", 2);

    srand(getpid() + pthread_self()); // graine différente
    *val = rand() % 255;
    printf("Valeur choisie par le thread %d = %d\n", num, *val);
    pthread_exit(val); // retourne un pointeur sur val
}

int main(int argc, char *argv[]){
    if (argc != 2) {
        printf("Usage : %s <NB threads>\n", argv[0]);
        exit(1);
    }

    int nbThreads = atoi(argv[1]);
    if (nbThreads > NB_THREADS_MAX) {
        nbThreads = NB_THREADS_MAX;
    }

    pthread_t threads[NB_THREADS_MAX];
    int indices[NB_THREADS_MAX]; // pour passer un numéro à chaque thread

    for (int i = 0; i < nbThreads; i++) {
        indices[i] = i;
        if (pthread_create(&threads[i], NULL, genererValeur, &indices[i]) != 0) {
            erreur("pthread_create", 1);
        }
    }

    int somme = 0;
    for (int i = 0; i < nbThreads; i++) {
        void* ret;
        if (pthread_join(threads[i], &ret) != 0) {
            erreur("pthread_join", 1);
        }
        int val = *(int*)ret;
        printf("Valeur retournee par le thread %d = %d\n", i, val);
        somme += val;
        free(ret);
    }

    printf("Somme = %d\n", somme);
    return 0;
}
