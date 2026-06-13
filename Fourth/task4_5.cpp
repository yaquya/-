// task_expression.cpp
#include <iostream>
#include <omp.h>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

// Функция для вывода вектора
void printVector(double* v, int n, const char* name) {
    cout << name << " = [";
    for (int i = 0; i < n; i++) {
        cout << v[i];
        if (i < n-1) cout << ", ";
    }
    cout << "]" << endl;
}

// Функция для вывода матрицы
void printMatrix(double* M, int n, const char* name) {
    cout << name << " =" << endl;
    for (int i = 0; i < n; i++) {
        cout << "  [";
        for (int j = 0; j < n; j++) {
            cout << M[i*n + j];
            if (j < n-1) cout << ", ";
        }
        cout << "]" << endl;
    }
}

// ПОСЛЕДОВАТЕЛЬНАЯ ВЕРСИЯ
// Вычисляет: result = b * (A - C) - d
void sequentialExpression(double* A, double* C, double* b, double* d, double* result, int n) {
    // ШАГ 1: Вычисляем M = A - C (матрица n x n)
    double* M = new double[n * n];
    for (int i = 0; i < n * n; i++) {
        M[i] = A[i] - C[i];
    }
    
    // ШАГ 2: Умножаем M на b: temp = M * b (вектор n)
    double* temp = new double[n];
    for (int i = 0; i < n; i++) {
        double sum = 0.0;
        for (int j = 0; j < n; j++) {
            sum += M[i * n + j] * b[j];
        }
        temp[i] = sum;
    }
    
    // ШАГ 3: Вычитаем d: result = temp - d
    for (int i = 0; i < n; i++) {
        result[i] = temp[i] - d[i];
    }
    
    delete[] M;
    delete[] temp;
}

// ПАРАЛЛЕЛЬНАЯ ВЕРСИЯ (OpenMP)
void parallelExpression(double* A, double* C, double* b, double* d, double* result, int n) {
    // ШАГ 1: Параллельное вычисление M = A - C
    double* M = new double[n * n];
    #pragma omp parallel for
    for (int i = 0; i < n * n; i++) {
        M[i] = A[i] - C[i];
    }
    
    // ШАГ 2: Параллельное умножение матрицы на вектор
    double* temp = new double[n];
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        double sum = 0.0;
        for (int j = 0; j < n; j++) {
            sum += M[i * n + j] * b[j];
        }
        temp[i] = sum;
    }
    
    // ШАГ 3: Параллельное вычитание
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        result[i] = temp[i] - d[i];
    }
    
    delete[] M;
    delete[] temp;
}

// Функция для проверки корректности (сравнение последовательного и параллельного результатов)
bool checkResult(double* seq, double* par, int n, double epsilon = 1e-9) {
    for (int i = 0; i < n; i++) {
        if (fabs(seq[i] - par[i]) > epsilon) {
            cout << "Mismatch at index " << i << ": " << seq[i] << " vs " << par[i] << endl;
            return false;
        }
    }
    return true;
}

int main() {
    int n = 5;  // размерность (можно менять)
    
    cout << "=== EXPRESSION: b * (A - C) - d ===" << endl;
    cout << "Matrix size: " << n << " x " << n << endl;
    cout << "Vector size: " << n << endl;
    cout << endl;
    
    // ВЫДЕЛЯЕМ ПАМЯТЬ
    double* A = new double[n * n];
    double* C = new double[n * n];
    double* b = new double[n];
    double* d = new double[n];
    double* seq_result = new double[n];
    double* par_result = new double[n];
    
    // ИНИЦИАЛИЗАЦИЯ СЛУЧАЙНЫМИ ЧИСЛАМИ
    srand(42);
    for (int i = 0; i < n * n; i++) {
        A[i] = rand() % 10;  // числа от 0 до 9
        C[i] = rand() % 10;
    }
    for (int i = 0; i < n; i++) {
        b[i] = rand() % 10;
        d[i] = rand() % 10;
    }
    
    // ВЫВОД ДАННЫХ (для маленьких матриц)
    if (n <= 6) {
        printMatrix(A, n, "A");
        printMatrix(C, n, "C");
        printVector(b, n, "b");
        printVector(d, n, "d");
        cout << endl;
    }
    
    // ПОСЛЕДОВАТЕЛЬНОЕ ВЫЧИСЛЕНИЕ
    double start_seq = omp_get_wtime();
    sequentialExpression(A, C, b, d, seq_result, n);
    double end_seq = omp_get_wtime();
    double seq_time = (end_seq - start_seq) * 1000;
    
    // ПАРАЛЛЕЛЬНОЕ ВЫЧИСЛЕНИЕ
    double start_par = omp_get_wtime();
    parallelExpression(A, C, b, d, par_result, n);
    double end_par = omp_get_wtime();
    double par_time = (end_par - start_par) * 1000;
    
    // ВЫВОД РЕЗУЛЬТАТОВ
    printVector(seq_result, n, "Result (sequential)");
    printVector(par_result, n, "Result (parallel)");
    cout << endl;
    
    // ПРОВЕРКА КОРРЕКТНОСТИ
    bool correct = checkResult(seq_result, par_result, n);
    if (correct) {
        cout << "✓ Results match! Parallel implementation is correct." << endl;
    } else {
        cout << "✗ Results differ! Check implementation." << endl;
    }
    
    // ВРЕМЯ ВЫПОЛНЕНИЯ
    cout << "\n=== PERFORMANCE ===" << endl;
    cout << "Sequential time: " << seq_time << " ms" << endl;
    cout << "Parallel time:   " << par_time << " ms" << endl;
    cout << "Speedup:         " << seq_time / par_time << "x" << endl;
    
    // ОЧИСТКА ПАМЯТИ
    delete[] A;
    delete[] C;
    delete[] b;
    delete[] d;
    delete[] seq_result;
    delete[] par_result;
    
    system("pause");
    return 0;
}