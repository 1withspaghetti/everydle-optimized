MODE ?= debug  # Default to debug mode

CC = gcc
ifeq ($(MODE),debug)
    CFLAGS = -Wall -pedantic -g
else
    CFLAGS = -Wall -pedantic -O3
endif

MAIN = main
OBJS = main.c
FILES = answers.txt guesses.txt

all : $(MAIN) $(FILES)

$(MAIN) : $(OBJS)
	$(CC) $(CFLAGS) -o $(MAIN) $(OBJS)

answers.txt :
	curl -s -O https://everydle.jakeo.dev/answers.txt

guesses.txt :
	curl -s -O https://everydle.jakeo.dev/guesses.txt

clean :
	rm $(MAIN)