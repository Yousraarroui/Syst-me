all: simulation

simulation: main.o pilote.o controle.o
	gcc -o simulation main.o pilote.o controle.o

main.o: main.c
	gcc -c main.c

pilote.o: pilote.c
	gcc -c pilote.c

controle.o: controle.c
	gcc -c controle.c

clean:
	rm -f *.o simulation