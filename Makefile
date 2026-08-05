CC=gcc
CFLAGS=-Wall

TARGET=prog04
SRC=main.c

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
