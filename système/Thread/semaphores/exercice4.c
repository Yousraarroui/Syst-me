#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

int compteur = 0;
int N;
sem_t mutex;
sem_t barriere;

void* thread_rdv(void* arg) {
    int id = *(int*)arg;

    printf("Thread %d : début traitement\n", id);
    usleep(rand() % 100000); // simulation d’un traitement

    sem_wait(&mutex);
    compteur++;
    if (compteur == N) {
        for (int i = 0; i < N; i++) {
            sem_post(&barriere);
        }
    }
    sem_post(&mutex);

    sem_wait(&barriere);
    printf("Thread %d : a passé la barrière\n", id);

    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage : %s <NB_THREADS>\n", argv[0]);
        return 1;
    }

    N = atoi(argv[1]);
    pthread_t* threads = malloc(N * sizeof(pthread_t));
    int* ids = malloc(N * sizeof(int));

    sem_init(&mutex, 0, 1);
    sem_init(&barriere, 0, 0);
    srand(time(NULL));

    for (int i = 0; i < N; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_rdv, &ids[i]);
    }

    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&mutex);
    sem_destroy(&barriere);
    free(threads);
    free(ids);

    return 0;
}
