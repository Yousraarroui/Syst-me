#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NBLMAX 10
#define NBCMAX 10

float mat[NBLMAX][NBCMAX];
float resultat[NBLMAX];
int nbLignes = 2, nbColonnes = 3; // valeurs par defaut (modifiables via argv)

// ----- FONCTIONS UTILISATEUR FOURNIES (simulees ici) -----
void saisirMatrice(float mat[NBLMAX][NBCMAX], int nbL, int nbC) {
    for (int i = 0; i < nbL; i++) {
        for (int j = 0; j < nbC; j++) {
            printf("Entrez mat[%d][%d] : ", i, j);
            scanf("%f", &mat[i][j]);
        }
    }
}

float sommeLigne(float mat[NBLMAX][NBCMAX], int nbL, int nbC, int numL) {
    float somme = 0;
    for (int j = 0; j < nbC; j++) {
        somme += mat[numL][j];
    }
    return somme;
}

// ----- THREAD WORKER POUR UNE LIGNE -----
void* traiterLigne(void* arg) {
    int numL = *(int*)arg;
    resultat[numL] = sommeLigne(mat, nbLignes, nbColonnes, numL);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc == 3) {
        nbLignes = atoi(argv[1]);
        nbColonnes = atoi(argv[2]);
    }

    if (nbLignes > NBLMAX || nbColonnes > NBCMAX) {
        fprintf(stderr, "Erreur : dimensions trop grandes.\n");
        return 1;
    }

    saisirMatrice(mat, nbLignes, nbColonnes);

    pthread_t threads[NBLMAX];
    int rangs[NBLMAX];

    for (int i = 0; i < nbLignes; i++) {
        rangs[i] = i;
        pthread_create(&threads[i], NULL, traiterLigne, &rangs[i]);
    }

    float sommeTotale = 0;
    for (int i = 0; i < nbLignes; i++) {
        pthread_join(threads[i], NULL);
        printf("Somme ligne %d = %.2f\n", i, resultat[i]);
        sommeTotale += resultat[i];
    }

    printf("Somme totale = %.2f\n", sommeTotale);
    return 0;
}
