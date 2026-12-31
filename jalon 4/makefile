CC = gcc
CCFLAGS = -g -W -Wall -Werror
EXEC = jalon4

$(EXEC): main.o align.o text.o strhash.o list.o
	$(CC) main.o align.o text.o strhash.o list.o -lm -o $(EXEC)

main.o: main.c align.h text.h
	$(CC) $(CCFLAGS) -c main.c

align.o: align.c align.h text.h
	$(CC) $(CCFLAGS) -c align.c

text.o: text.c text.h
	$(CC) $(CCFLAGS) -c text.c

strhash.o: strhash.c strhash.h list.h
	$(CC) $(CCFLAGS) -c strhash.c

list.o: list.c list.h
	$(CC) $(CCFLAGS) -c list.c

clean:
	rm -f $(EXEC) main.o align.o text.o strhash.o list.o
