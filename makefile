CC=gcc
CFLAGS=-Wall

SRC=main.c

TARGET=exam-management-system

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)