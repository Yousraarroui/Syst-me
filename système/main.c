#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void pilote(int write_fd, int num_voiture, int periode);
void controle(int pipes[][2], int nb_pilotes);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage : %s <nb_pilotes> <periode_sec>\n", argv[0]);
        exit(1);
    }

    int nb_pilotes = atoi(argv[1]);
    int periode = atoi(argv[2]);

    int pipes[nb_pilotes][2];

    for (int i = 0; i < nb_pilotes; i++) {
        if (pipe(pipes[i]) == -1) {
            perror("Erreur pipe");
            exit(1);
        }
    }

    for (int i = 0; i < nb_pilotes; i++) {
        switch (fork()) {
            case -1:
                perror("Erreur fork");
                exit(1);
            case 0:
                for (int j = 0; j < nb_pilotes; j++) {
                    if (j != i) {
                        close(pipes[j][0]);
                        close(pipes[j][1]);
                    }
                }
                close(pipes[i][0]);
                pilote(pipes[i][1], i + 1, periode);
                exit(0);
            default:
                break;
        }
    }

    controle(pipes, nb_pilotes);

    for (int i = 0; i < nb_pilotes; i++) {
        wait(NULL);
    }

    return 0;
} 