#include <stdio.h>
#include <unistd.h>

void controle(int pipes[][2], int nb_pilotes) {
    FILE* fichiers[nb_pilotes];
    for (int i = 0; i < nb_pilotes; i++) {
        close(pipes[i][1]);
        fichiers[i] = fdopen(pipes[i][0], "r");
    }

    int finis = 0;
    while (finis < nb_pilotes) {
        for (int i = 0; i < nb_pilotes; i++) {
            int num, pid, x, y;
            if (fscanf(fichiers[i], "%d %d %d %d", &num, &pid, &x, &y) == 4) {
                if (x == -1) {
                    printf("\U0001F3C1 Voiture %d (pid %d) a terminé la course !\n", num, pid);
                    finis++;
                } else {
                    printf("\U0001F697 Voiture %d (pid %d) → Position : x = %d, y = %d\n", num, pid, x, y);
                }
            }
        }
    }
}