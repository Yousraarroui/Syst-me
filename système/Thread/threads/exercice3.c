#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

typedef struct {
    int valeur;
} Message;

Message* buffer;
int taille_buffer;
int index_prod = 0;
int index_cons = 0;
    
void* producteur(void* arg){
    int nb_depots = (*(int*)arg);
    for(int i = 0; i < nb_depots; i++){
        Message msg;
        msg.valeur = rand() % 100;
        
        buffer[index_prod] = msg;
        printf("Producteur %lu dépose %d à l'indice %d\n", pthread_self(), msg.valeur, index_prod);
        index_prod = (index_prod + 1) % taille_buffer;
        usleep(rand() % 100000);
    }
    return NULL;
}

void* consommateur(void* arg){
    int nb_cons = (*(int*)arg);
    for(int i = 0; i < nb_cons; i++){
        Message msg = buffer[index_cons];
        printf("Consommateur %lu lit %d à l'indice %d\n", pthread_self(), msg.valeur, index_cons);
        index_cons = (index_cons + 1) % taille_buffer;
        usleep(rand() % 100000);
    }
    return NULL;
}


int main(int argc, char* argv[]){
    if (argc != 6){
        printf("Usage : %s <Producteurs> <Consommateurs> <Depots> <Consommations> <Taille_tab>\n", argv[0]);
        exit(1);
    }
    
    int producteurs = atoi(argv[1]);
    int consommateurs = atoi(argv[2]);
    int depots = atoi(argv[3]);
    int consommations = atoi(argv[4]);
    int taille_tab = atoi(argv[5]);

    buffer = (Message*)malloc(taille_tab * sizeof(Message));
    if (buffer == NULL){
        printf("Erreur : impossible d'allouer le buffer\n");
        exit(1);
    }

    pthread_t* producteurs_threads = (pthread_t*)malloc(producteurs * sizeof(pthread_t));
    pthread_t* consommateurs_threads = (pthread_t*)malloc(consommateurs * sizeof(pthread_t));
    
    for(int i = 0; i < producteurs; i++){
        pthread_create(&producteurs_threads[i], NULL, producteur, &depots);
    }
    for(int i = 0; i < consommateurs; i++){
        pthread_create(&consommateurs_threads[i], NULL, consommateur, &consommations);
    }
    
    for(int i = 0; i < producteurs; i++){
        pthread_join(producteurs_threads[i], NULL);
    }
    for(int i = 0; i < consommateurs; i++){
        pthread_join(consommateurs_threads[i], NULL);
    }
    
    free(producteurs_threads);
    free(consommateurs_threads);
    free(buffer);
    
    return 0;
}
