#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(int argc, char *argv[]){
    if (argc != 3) {
        fprintf(stderr, "Usage : %s <nf> <nm>\n", argv[0]);
        exit(1);
    }

    int nf = atoi(argv[1]);
    int nm = atoi(argv[2]);

    for(int i = 0; i < nf; i++){
        switch (fork())
        {
        case -1:
            /* code */
            perror("Erreur fork");
            exit(0);
        
        case 0:
            /* code */
            for(int j = 0; j < nm; j++){
                printf("Activite rang %d : identifiant = %d\n", i, getpid());
            }
            exit(i);
        default:
            break;
        }
    }

    for(int k = 0; k < nf; k++){
        int status;
        pid_t pid = wait(&status);
        if (pid > 0 && WIFEXITED(status)) {
            int rang = WEXITSTATUS(status);
            printf("Valeur retournee par le fils %d = %d\n", pid, rang);
        }
        
    }
    return 0;
}