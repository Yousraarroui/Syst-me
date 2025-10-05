#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

int solde; // solde global partagé

typedef struct {
    int nb_ops;
} thread_arg;

void* operation_thread(void* arg) {
    thread_arg* t_arg = (thread_arg*)arg;
    for(int i = 0; i < t_arg->nb_ops; i++) {
        int montant = rand() % 10 + 1;
        int is_credit = rand() % 2; // 0 = débit, 1 = crédit

        if (is_credit) {
            solde += montant;
            printf("Credit %lu : credit (%d) => solde = %d\n",
                   (unsigned long)pthread_self(), montant, solde);
        } else {
            if (solde < montant) {
                printf("Debit %lu : si debit de %d le solde (%d) sera debiteur\n",
                       (unsigned long)pthread_self(), montant, solde);
            }
            solde -= montant;
            printf("Debit %lu : debit (%d) => solde = %d\n",
                   (unsigned long)pthread_self(), montant, solde);
        }
        usleep(rand() % 100000); // temporisation
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage : %s <NT> <SOLDE_INIT> <NB_OPS>\n", argv[0]);
        exit(1);
    }

    int NT = atoi(argv[1]);
    solde = atoi(argv[2]);
    int NB_OPS = atoi(argv[3]);
    srand(time(NULL));

    pthread_t threads[NT];
    thread_arg args[NT];

    for(int i = 0; i < NT; i++) {
        args[i].nb_ops = NB_OPS;
        pthread_create(&threads[i], NULL, operation_thread, &args[i]);
    }

    for(int i = 0; i < NT; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Solde = %d\n", solde);
    return 0;
}