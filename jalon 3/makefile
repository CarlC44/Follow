CC = gcc
CCFLAGS = -g -W -Wall -Werror
EXEC = jalon3

$(EXEC): main.o text.o strhash.o list.o
	$(CC) main.o text.o strhash.o list.o -lm -o $(EXEC)

main.o: main.c text.h
	$(CC) $(CCFLAGS) -c main.c

text.o: text.c text.h
	$(CC) $(CCFLAGS) -c text.c

strhash.o: strhash.c strhash.h list.h
	$(CC) $(CCFLAGS) -c strhash.c

list.o: list.c list.h
	$(CC) $(CCFLAGS) -c list.c

clean:
	rm -f $(EXEC) main.o text.o strhash.o list.o