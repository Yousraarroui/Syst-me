#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <semaphore.h>

typedef struct {
    int valeur;
} Message;

Message* buffer;
int taille_buffer;
int index_prod = 0;
int index_cons = 0;

sem_t places;
sem_t produits;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int id;
    int nb;
} thread_arg;


void* producteur(void* arg){
    thread_arg* t_arg = (thread_arg*)arg;

    for(int i = 0; i < t_arg->nb; i++){
        Message msg;
        msg.valeur = rand() % 100;

        sem_wait(&places);
        pthread_mutex_lock(&mutex);

        buffer[index_prod] = msg;
        printf("Producteur %d dépose %d à l'indice %d\n", t_arg->id, msg.valeur, index_prod);
        index_prod = (index_prod + 1) % taille_buffer;

        pthread_mutex_unlock(&mutex);
        sem_post(&produits);

        usleep(rand() % 100000);
    }
    return NULL;
}

void* consommateur(void* arg){
    thread_arg* t_arg = (thread_arg*)arg;

    for(int i = 0; i < t_arg->nb; i++){
        sem_wait(&produits);
        pthread_mutex_lock(&mutex);

        Message msg = buffer[index_cons];
        printf("Consommateur %d lit %d à l'indice %d\n", t_arg->id, msg.valeur, index_cons);
        index_cons = (index_cons + 1) % taille_buffer;

        pthread_mutex_unlock(&mutex);
        sem_post(&places);

        usleep(rand() % 100000);
    }
    return NULL;
}


int main(int argc, char* argv[]){
    if (argc != 6){
        printf("Usage : %s <Producteurs> <Consommateurs> <Depots> <Consommations> <Taille_tab>\n", argv[0]);
        return 1;
    }
    
    int NP = atoi(argv[1]);
    int NC = atoi(argv[2]);
    int NB_DEPOTS = atoi(argv[3]);
    int NB_CONS = atoi(argv[4]);
    int taille_tab = atoi(argv[5]);
    taille_buffer = taille_tab;

    buffer = malloc(taille_tab * sizeof(Message));
    if (!buffer){
        perror("malloc");
        exit(1);
    }

    sem_init(&places, 0, taille_tab);
    sem_init(&produits, 0, 0);

    pthread_t producteurs[NP];
    pthread_t consommateurs[NC];
    thread_arg args_prod[NP];
    thread_arg args_cons[NC];

    srand(time(NULL));
    
    for(int i = 0; i < NP; i++){
        args_prod[i].id = i;
        args_prod[i].nb = NB_DEPOTS;
        pthread_create(&producteurs[i], NULL, producteur, &args_prod[i]);
    }
    for(int i = 0; i < NC; i++){
        args_cons[i].id = i;
        args_cons[i].nb = NB_CONS;
        pthread_create(&consommateurs[i], NULL, consommateur, &args_cons[i]);
    }
    
    for(int i = 0; i < NP; i++){
        pthread_join(producteurs[i], NULL);
    }
    for(int i = 0; i < NC; i++){
        pthread_join(consommateurs[i], NULL);
    }
    
    sem_destroy(&places);
    sem_destroy(&produits);
    free(buffer);
    
    return 0;
}