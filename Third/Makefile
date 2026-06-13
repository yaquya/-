# Makefile для компиляции всех заданий OpenMP

CC = g++
CFLAGS = -fopenmp -O2 -Wall

all: task1 task2 task3

task1: first.cpp
	$(CC) $(CFLAGS) -o task1 first.cpp

task2: second.cpp
	$(CC) $(CFLAGS) -o task2 second.cpp

clean:
	rm -f task1 task2 task3

run1: task1
	./task1

run2: task2
	./task2

run-all: all
	@echo "\n=== Запуск task1 ===" && ./task1
	@echo "\n=== Запуск task2 ===" && ./task2

.PHONY: all clean run1 run2 run-all