# Makefile для компиляции всех заданий OpenMP

CC = g++
CFLAGS = -fopenmp -O2 -Wall

all: task3 task4 task5

task3: task3_for_schedule.cpp
	$(CC) $(CFLAGS) -o task3 task3_for_schedule.cpp

task4: task4_sections.cpp
	$(CC) $(CFLAGS) -o task4 task4_sections.cpp

task5: task5_integral.cpp
	$(CC) $(CFLAGS) -o task5 task5_integral.cpp -lm

clean:
	rm -f task3 task4 task5

run3: task3
	./task3

run4: task4
	./task4

run5: task5
	./task5

run-all: all
	@echo "\n=== Запуск task3 ===" && ./task3
	@echo "\n=== Запуск task4 ===" && ./task4
	@echo "\n=== Запуск task5 ===" && ./task5

.PHONY: all clean run3 run4 run5 run-all