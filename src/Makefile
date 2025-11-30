# Makefile
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -pedantic -lm
TARGET = ../build/graph
OBJS = graph.o stack.o validation.o parser.o evaluation.o plot.o

all: $(TARGET)

$(TARGET): $(OBJS)
	mkdir -p ../build
	$(CC) $(CFLAGS) -o $@ $^ -lm

graph.o: graph.c graph.h
	$(CC) $(CFLAGS) -c graph.c

stack.o: stack.c graph.h
	$(CC) $(CFLAGS) -c stack.c

validation.o: validation.c graph.h
	$(CC) $(CFLAGS) -c validation.c

parser.o: parser.c graph.h
	$(CC) $(CFLAGS) -c parser.c

evaluation.o: evaluation.c graph.h
	$(CC) $(CFLAGS) -c evaluation.c

plot.o: plot.c graph.h
	$(CC) $(CFLAGS) -c plot.c

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
