#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

typedef struct {
    int rang;
    int NBM;
    int NBL;
} thread_arg;

int NBT;
int tour = 0; // Qui a le droit de parler ?
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* afficher(void* arg) {
    thread_arg* t = (thread_arg*)arg;

    for (int m = 0; m < t->NBM; m++) {

        // Attendre que ce soit son tour
        int attente = 1;
        while (attente) {
            pthread_mutex_lock(&mutex);
            if (tour == t->rang) {
                attente = 0;
            }
            pthread_mutex_unlock(&mutex);
            if (attente) usleep(1000); // Attente active (courte)
        }

        // Affichage du message
        for (int l = 0; l < t->NBL; l++) {
            printf("[Thread %d] Ligne %d du message %d\n", t->rang, l+1, m+1);
            usleep(10000);
        }

        // Donner la main au suivant
        pthread_mutex_lock(&mutex);
        tour = (tour + 1) % NBT;
        pthread_mutex_unlock(&mutex);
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

    for (int i = 0; i < NBT; i++) {
        args[i].rang = i;
        args[i].NBM = NBM;
        args[i].NBL = NBL;
        pthread_create(&threads[i], NULL, afficher, &args[i]);
    }

    for (int i = 0; i < NBT; i++) {
        pthread_join(threads[i], NULL);
    }

    free(args);
    return 0;
}
