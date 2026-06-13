# Makefile для компиляции всех заданий OpenMP

CC = g++
CFLAGS = -fopenmp -O2 -Wall

all: task1 task2 task3

task1: first.cpp
	$(CC) $(CFLAGS) -o task1 first.cpp

task2: second.cpp
	$(CC) $(CFLAGS) -o task2 second.cpp

task3: third.cpp
	$(CC) $(CFLAGS) -o task3 third.cpp -lm

clean:
	rm -f task1 task2 task3

run1: task1
	./task1

run2: task2
	./task2

run3: task3
	./task3

run-all: all
	@echo "\n=== Запуск task1 ===" && ./task1
	@echo "\n=== Запуск task2 ===" && ./task2
	@echo "\n=== Запуск task3 ===" && ./task3

.PHONY: all clean run1 run2 run3 run-all