CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2
TARGET = lab01.exe
OBJS = main.o grid.o input.o line.o fill.o stack.o bmp.o

ifeq ($(OS), Windows_NT)
    RM = del /Q
    RUN = .\$(TARGET)
else
    TARGET = lab01
    RM = rm -f
    RUN = ./$(TARGET)
endif

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

main.o: main.c grid.h input.h line.h fill.h stack.h bmp.h
	$(CC) $(CFLAGS) -c main.c

grid.o: grid.c grid.h
	$(CC) $(CFLAGS) -c grid.c

input.o: input.c input.h grid.h
	$(CC) $(CFLAGS) -c input.c

line.o: line.c line.h grid.h
	$(CC) $(CFLAGS) -c line.c

fill.o: fill.c fill.h grid.h stack.h
	$(CC) $(CFLAGS) -c fill.c

stack.o: stack.c stack.h
	$(CC) $(CFLAGS) -c stack.c

bmp.o: bmp.c bmp.h grid.h
	$(CC) $(CFLAGS) -c bmp.c

.PHONY: run clean

run: $(TARGET)
	$(RUN)

clean:
	-$(RM) $(OBJS) $(TARGET)
