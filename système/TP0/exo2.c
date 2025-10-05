#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>


int main(int argc, char *argv[]){
    if(argc != 4){
        printf("Usage : %s , <nf>, <nb>, <ns>", argv[0]);
        exit(1);
    }
}