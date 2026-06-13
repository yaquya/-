# Практическая работа №1: Директивы параллельных областей OpenMP

## Содержание
1. Базовый пример "Hello World" с параллельной областью
2. Операция редукции (суммирование массивов)
3. Директива for с разными schedule параметрами
4. Директива sections (разбиение цикла на части)
5. Численное интегрирование (3 метода: reduction, for, sections)

## Компиляция
```bash
# Linux с g++
g++ -fopenmp program.cpp -o program

# Windows с MinGW
g++ -fopenmp program.cpp -o program.exe

# Visual Studio
cl /openmp program.cpp
```

## Запуск

```
# Установка количества потоков
export OMP_NUM_THREADS=4  # Linux
set OMP_NUM_THREADS=4     # Windows

./program
```