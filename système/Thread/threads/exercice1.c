#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(int argc, char *argv[]){

    if (argc != 3){
        printf("Usage : %s <NA> <NF>\n", argv[0]);
        exit(1);
    }

    int NA = atoi(argv[1]);
    int NF = atoi(argv[2]);
    pid_t pid;
    int cr;

    for(int i = 0; i < NA; i++){
        switch(fork()){
            case -1:   
                perror("fork");
                break; 

            case 0: 
                srand(getpid());
                for(int j = 0; j < NF; j++){
                    int delai = rand() % 100000;
                    printf("Activite rang %d : identifiant = %d (delai = %d)\n", i, getpid(), rand() % 100);
                    usleep(d);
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
