CC= gcc 
CCFLAGS= -g -W -Wall -Werror 
jalon1 : list.o main.o 
	$(CC) list.o main.o -o jalon1 
list.o : list.c list.h 
	$(CC) $(CCFLAGS) -c list.c
main.o : main.c list.h 
	$(CC) $(CCFLAGS) -c main.c 
clean : 
	rm -f jalon1 list.o main.o
