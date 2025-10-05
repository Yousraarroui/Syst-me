#include <stdio.h>  // Inclusion de la bibliothèque standard d'entrée/sortie
#include <pthread.h>  // Inclusion de la bibliothèque pour la gestion des threads
#include <unistd.h>  // Inclusion de la bibliothèque pour les fonctions POSIX
#include <stdlib.h>  // Inclusion de la bibliothèque standard pour les fonctions utilitaires
#include <sys/wait.h>  // Inclusion de la bibliothèque pour la gestion des processus

// Structure pour passer les arguments aux threads
typedef struct {
    int id;  // Identifiant du thread
    int nf;  // Nombre de fois que le thread doit effectuer son activité
} thread_arg;

// Fonction exécutée par chaque thread
void* thread_function(void* arg){
    thread_arg* params = (thread_arg*)arg;  // Conversion de l'argument en type thread_arg
    
    // Boucle pour effectuer l'activité du thread un certain nombre de fois
    for(int j = 0; j < params->nf; j++){
        // Affichage de l'identifiant du thread et d'un délai aléatoire
        int delai = rand() % 101;  // Génère un délai aléatoire entre 0 et 100 ms
        printf("Thread %d : mon identificateur est %lu (delai = %d)\n", 
               params->id, pthread_self(), delai);
        usleep(delai * 1000);  // Pause pour simuler un délai aléatoire en microsecondes
    }
    return (void*)(long)params->id;  // Retourne l'identifiant du thread
}

int main(int argc, char *argv[]){

    // Vérification du nombre d'arguments
    if (argc != 3){
        printf("Usage : %s <NA> <NF>\n", argv[0]);  // Affichage de l'usage correct
        exit(1);  // Sortie du programme en cas d'erreur
    }

    int NA = atoi(argv[1]);  // Conversion du premier argument en entier (nombre de threads)
    int NF = atoi(argv[2]);  // Conversion du deuxième argument en entier (nombre d'activités par thread)

    pthread_t threads[NA];  // Tableau pour stocker les identifiants des threads
    thread_arg args[NA];  // Tableau pour stocker les arguments à passer aux threads
    void* retvals[NA];  // Tableau pour stocker les valeurs de retour des threads

    // Création des threads
    for(int i = 0; i < NA; i++){
        args[i].id = i;  // Initialisation de l'identifiant du thread
        args[i].nf = NF;  // Initialisation du nombre d'activités
        pthread_create(&threads[i], NULL, thread_function, &args[i]);  // Création du thread
    }

    // Attente de la fin des threads et récupération des valeurs de retour
    for(int i = 0; i < NA; i++){
        pthread_join(threads[i], &retvals[i]);  // Attente de la fin du thread
        // Affichage de la valeur retournée par le thread
        printf("Valeur retournee par le thread %lu = %d\n", 
               threads[i], (int)(long)retvals[i]);
    }

    return 0;  // Fin du programme
}    
