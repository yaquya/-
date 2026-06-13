# Makefile для компиляции всех заданий OpenMP
# Задания 1: task1_1.cpp, task1_5.cpp
# Задания 2: task2_1.cpp, task2_5.cpp
# Задания 3: task3_1.cpp, task3_5.cpp

CC = g++
CFLAGS = -fopenmp -O2 -Wall
LDFLAGS = -lm

# Все исполняемые файлы
TARGETS = task1_1 task1_5 task2_1 task2_5 task3_1 task3_5 task4_5

all: $(TARGETS)

# ЗАДАНИЯ 1
task1_1: task1_1.cpp
	$(CC) $(CFLAGS) -o task1_1 task1_1.cpp $(LDFLAGS)

task1_5: task1_5.cpp
	$(CC) $(CFLAGS) -o task1_5 task1_5.cpp $(LDFLAGS)

# ЗАДАНИЯ 2
task2_1: task2_1.cpp
	$(CC) $(CFLAGS) -o task2_1 task2_1.cpp $(LDFLAGS)

task2_5: task2_5.cpp
	$(CC) $(CFLAGS) -o task2_5 task2_5.cpp $(LDFLAGS)

# ЗАДАНИЯ 3
task3_1: task3_1.cpp
	$(CC) $(CFLAGS) -o task3_1 task3_1.cpp $(LDFLAGS)

task3_5: task3_5.cpp
	$(CC) $(CFLAGS) -o task3_5 task3_5.cpp $(LDFLAGS)

task4_5: task4_5.cpp
	$(CC) $(CFLAGS) -o task4_5 task4_5.cpp $(LDFLAGS)

# ЗАПУСК ОТДЕЛЬНЫХ ЗАДАНИЙ
run1_1: task1_1
	./task1_1

run1_5: task1_5
	./task1_5

run2_1: task2_1
	./task2_1

run2_5: task2_5
	./task2_5

run3_1: task3_1
	./task3_1

run3_5: task3_5
	./task3_5
run4_5: task4_5
	./task4_5

# ЗАПУСК ВСЕХ ЗАДАНИЙ ПО ГРУППАМ
run1: task1_1 task1_5
	@echo "\n=== Task 1.1 ===" && ./task1_1
	@echo "\n=== Task 1.5 ===" && ./task1_5

run2: task2_1 task2_5
	@echo "\n=== Task 2.1 ===" && ./task2_1
	@echo "\n=== Task 2.5 ===" && ./task2_5

run3: task3_1 task3_5
	@echo "\n=== Task 3.1 ===" && ./task3_1
	@echo "\n=== Task 3.5 ===" && ./task3_5

# ЗАПУСК ВСЕГО
run-all: $(TARGETS)
	@echo "\n=== TASK 1.1 ===" && ./task1_1
	@echo "\n=== TASK 1.5 ===" && ./task1_5
	@echo "\n=== TASK 2.1 ===" && ./task2_1
	@echo "\n=== TASK 2.5 ===" && ./task2_5
	@echo "\n=== TASK 3.1 ===" && ./task3_1
	@echo "\n=== TASK 3.5 ===" && ./task3_5
	@echo "\n=== TASK 4.5 ===" && ./task4_5

# ОЧИСТКА
clean:
	rm -f $(TARGETS)

.PHONY: all clean run1_1 run1_5 run2_1 run2_5 run3_1 run3_5 run4_5 run1 run2 run3 run-all