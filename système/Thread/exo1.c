#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

#define NB_FILS_MAX 2

void erreur(char *msg, int codeRet){
    perror(msg);
    exit(codeRet);
}

void genererValeur(int num){
    int val;

    srand(getpid());
    val = rand() % 255;
    printf("Valeur choisie par le fils %d (%d) = %d\n", num, getpid(), val);
    exit(val);
}

int main(int argc, char *argv[]){
    int i, nbFils, cr, val, somme = 0;
    pid_t pidFils[NB_FILS_MAX], pid;

    if(argc != 2){
        printf("Usage : %s <NB fils>\n", argv[0]);
        exit(1);
    }

    nbFils = atoi(argv[1]);
    if(nbFils > NB_FILS_MAX){
        nbFils = NB_FILS_MAX;
    }

    for(int i = 0; i < nbFils; i++){
        switch(pidFils[i] = fork()){
            case -1: erreur("fork", 1);
            case 0: genererValeur(i);
            default: break;
        }
    }
    while((pid = wait(&cr) != -1)){
        val = WEXITSTATUS(cr);
        printf("Valeur retournee par le fils %d = %d\n", pid, val);
        somme += val;
    }
    printf("Somme = %d \n", somme);
    return 0;    
}