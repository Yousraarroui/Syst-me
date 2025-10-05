#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main(int argc, char *argv[]){

    if (argc != 3) {
        printf("Usage : %s <NA> <NF>\n", argv[0]);
        exit(1);
    }

    int NA, NF;
    pid_t pid;
    int cr;

    NA = atoi(argv[1]);
    NF = atoi(argv[2]);
    
    srand(time(NULL));  // Initialize random seed

    for(int i = 0; i < NA; i++){
        switch(fork()){
            case -1: perror("fork");
            case 0: 
                for(int j = 0; j < NF; j++) {
                    printf("Activite rang %d : identifiant = %d (delai = %d)\n", i, getpid(), rand() % 100);
                    usleep(rand() % 100000);  // Delay between 0 and 100ms
                }
                exit(i);
            default:
                break;
        }
    }

    while((pid = wait(&cr)) != -1){
        int val = WEXITSTATUS(cr);
        printf("Valeur retournee par le fils %d = %d\n", pid, val);
    }

    return 0;
}
    
