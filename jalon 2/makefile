CC = gcc
CCFLAGS = -W -Wall -Werror

jalon2: strhash.o main.o list.o
	$(CC) strhash.o main.o list.o -lm -o jalon2

strhash.o: strhash.c strhash.h list.h
	$(CC) $(CCFLAGS) -c strhash.c

main.o: main.c strhash.h
	$(CC) $(CCFLAGS) -c main.c

list.o: list.c list.h
	$(CC) $(CCFLAGS) -c list.c

clean:
	rm -f jalon2 strhash.o main.o list.o