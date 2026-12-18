CC = gcc
CFLAGS = -Wall -Wextra -std=c11

all: contact_manager

contact_manager: main.c
	$(CC) $(CFLAGS) main.c -o contact_manager

clean:
	rm -f contact_manager contacts.dat temp.dat
	