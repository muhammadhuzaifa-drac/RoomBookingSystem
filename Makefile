CC = gcc
CFLAGS = -Wall -Wextra -std=c99

all: booking_system.exe

booking_system.exe: main.o hotel.o
	$(CC) $(CFLAGS) main.o hotel.o -o booking_system.exe

main.o: main.c hotel.h
	$(CC) $(CFLAGS) -c main.c

hotel.o: hotel.c hotel.h
	$(CC) $(CFLAGS) -c hotel.c

clean:
	@del /q /f *.o *.exe 2>nul || rm -f *.o *.exe
