#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

typedef struct {
    int rang;
    int NBM;
    int NBL;
} thread_arg;

sem_t* sems; // tableau de sémaphores
int NBT;     // nombre total de threads

void* afficher(void* arg) {
    thread_arg* t = (thread_arg*)arg;

    for (int m = 0; m < t->NBM; m++) {
        sem_wait(&sems[t->rang]);

        for (int l = 0; l < t->NBL; l++) {
            printf("[Thread %d] Ligne %d du message %d\n", t->rang, l+1, m+1);
            usleep(10000);
        }

        sem_post(&sems[(t->rang + 1) % NBT]);
    }

    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        printf("Usage : %s <NBT> <NBM> <NBL>\n", argv[0]);
        return 1;
    }

    NBT = atoi(argv[1]);
    int NBM = atoi(argv[2]);
    int NBL = atoi(argv[3]);

    pthread_t threads[NBT];
    thread_arg* args = malloc(NBT * sizeof(thread_arg));
    sems = malloc(NBT * sizeof(sem_t));

    for (int i = 0; i < NBT; i++) {
        sem_init(&sems[i], 0, i == 0 ? 1 : 0); // Seul le thread 0 démarre
    }

    for (int i = 0; i < NBT; i++) {
        args[i].rang = i;
        args[i].NBM = NBM;
        args[i].NBL = NBL;
        pthread_create(&threads[i], NULL, afficher, &args[i]);
    }

    for (int i = 0; i < NBT; i++) {
        pthread_join(threads[i], NULL);
        sem_destroy(&sems[i]);
    }

    free(sems);
    free(args);
    return 0;
}
