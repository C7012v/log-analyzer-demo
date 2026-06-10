CC=gcc
CFLAGS=-Wall -Wextra -O2

all:
	$(CC) $(CFLAGS) log_analyzer.c -o log_analyzer

run:
	./log_analyzer log.txt

clean:
	rm -f log_analyzer
