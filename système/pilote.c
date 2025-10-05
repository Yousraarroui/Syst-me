#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

void progresser(int *x, int *y) {
    *x += rand() % 5 + 1;
    *y += rand() % 3 - 1;
}

int estArrive(int x, int y) {
    return x >= 50;
}

void pilote(int write_fd, int num_voiture, int periode) {
    int x = 0, y = 0;
    srand(getpid());

    while (!estArrive(x, y)) {
        progresser(&x, &y);
        dprintf(write_fd, "%d %d %d %d\n", num_voiture, getpid(), x, y);
        sleep(periode);
    }

    dprintf(write_fd, "%d %d -1 -1\n", num_voiture, getpid());
    exit(0);
}