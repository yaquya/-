// task1_5.cpp
#include <iostream>
#include <omp.h>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    int m = 6;  // строки
    int n = 8;  // столбцы
    
    cout << "=== TASK 1.5 ===" << endl;
    cout << "Matrix size: " << m << " x " << n << endl;
    
    // СОЗДАЁМ МАТРИЦУ
    double** A = new double*[m];
    for (int i = 0; i < m; i++) {
        A[i] = new double[n];
        for (int j = 0; j < n; j++) {
            A[i][j] = rand() % 10;
        }
    }
    
    // ВЫВОДИМ МАТРИЦУ
    cout << "\nMatrix A:" << endl;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cout << A[i][j] << " ";
        }
        cout << endl;
    }
    
    // МАССИВ ДЛЯ СУММ СТОЛБЦОВ
    double* columnSums = new double[n]();
    
    #pragma omp parallel
    {
        int threadID = omp_get_thread_num();
        
        // Каждый поток перебирает столбцы
        #pragma omp for
        for (int j = 0; j < n; j++) {
            bool shouldSum = false;
            
            // ПРАВИЛО: столбец j кратен номеру нити?
            if (threadID == 0) {
                // Нить 0 складывает столбец 0
                shouldSum = (j == 0);
            } else {
                // Нить i складывает столбцы, где j делится на i
                shouldSum = (j % threadID == 0);
            }
            
            if (shouldSum) {
                double sum = 0.0;
                for (int i = 0; i < m; i++) {
                    sum += A[i][j];
                }
                
                // Сохраняем результат
                #pragma omp critical
                {
                    columnSums[j] = sum;
                    cout << "\nThread " << threadID << " summed column " 
                         << j << " = " << sum;
                }
            }
        }
    }
    
    // ВЫВОД РЕЗУЛЬТАТА
    cout << "\n\nColumn sums (only for columns multiple of thread number):" << endl;
    for (int j = 0; j < n; j++) {
        if (j == 0 || j % 2 == 0 || j % 3 == 0 || j % 4 == 0) {
            cout << "Column " << j << ": " << columnSums[j] << endl;
        }
    }
    
    // ЧИСТКА ПАМЯТИ
    for (int i = 0; i < m; i++) delete[] A[i];
    delete[] A;
    delete[] columnSums;
    
    system("pause");
    return 0;
}