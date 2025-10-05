#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>


#define VAL 100

void *f_thread (void *p) {
    int *cr = malloc(sizeof(int));
    printf("\tDebut du thread compagnon ");
    printf("\tIci le thread numero: %lu \n", pthread_self());
    *cr = VAL;
    *cr -= 58;
    printf("\tValeur retournee: %d \n", *cr);
    pthread_exit((void*)cr);
}

int main(){
    pthread_t ptid;
    int *res = NULL;

    printf("Debut du thread principal\n");

    if (pthread_create(&ptid, NULL, f_thread, NULL) != 0){
        perror("Probleme lors de la creation du thread compagnon:");
        exit(99);
    }

    pthread_join(ptid, (void**) &res);

    printf("Test resultat : %d\n", *res);
    free(res);
    printf("Fin du thread principal\n");
}