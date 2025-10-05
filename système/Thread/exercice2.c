#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

// Fonction exécutée par chaque thread
void* thread_function(void* arg) {
    int rang = (int)(long)arg;
    int nb_affichages = (int)(long)arg >> 16;  // Utilise les 16 bits supérieurs pour NF
    
    for(int i = 0; i < nb_affichages; i++) {
        printf("Activite rang %d : identifiant = %lu (delai = %d)\n", 
               rang, 
               (unsigned long)pthread_self(), 
               rand() % 100);
        usleep(rand() % 100000);  // Delay between 0 and 100ms
    }
    
    return (void*)(long)rang;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage : %s <NA> <NF>\n", argv[0]);
        exit(1);
    }

    int NA = atoi(argv[1]);
    int NF = atoi(argv[2]);
    
    srand(time(NULL));  // Initialize random seed

    // Tableaux pour stocker les threads
    pthread_t threads[NA];
    void* retvals[NA];

    // Création des threads
    for(int i = 0; i < NA; i++) {
        // Combine rang et NF dans un seul argument
        long arg = i | (NF << 16);
        
        if(pthread_create(&threads[i], NULL, thread_function, (void*)arg) != 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    // Attente de la fin des threads et récupération des valeurs de retour
    for(int i = 0; i < NA; i++) {
        if(pthread_join(threads[i], &retvals[i]) != 0) {
            perror("pthread_join");
            exit(1);
        }
        printf("Valeur retournee par le thread %lu = %ld\n", 
               (unsigned long)threads[i], 
               (long)retvals[i]);
    }

    return 0;
} 