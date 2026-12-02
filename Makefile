MODE ?= debug  # Default to debug mode

CC = gcc
ifeq ($(MODE),debug)
    CFLAGS = -Wall -pedantic -g
else
    CFLAGS = -Wall -pedantic -O3
endif

MAIN = main
OBJS = main.o util.o cQueue.o
FILES = answers.txt guesses.txt

all : $(MAIN) $(FILES)

$(MAIN) : $(OBJS)
	$(CC) $(CFLAGS) -o $(MAIN) $(OBJS)

main.o : main.c util.h cQueue.h
	$(CC) $(CFLAGS) -c main.c

util.o : util.c util.h
	$(CC) $(CFLAGS) -c util.c

cQueue.o : cQueue.c cQueue.h
	$(CC) $(CFLAGS) -c cQueue.c

answers.txt :
	curl -s -O https://everydle.jakeo.dev/answers.txt

guesses.txt :
	curl -s -O https://everydle.jakeo.dev/guesses.txt

clean :
	rm $(MAIN)