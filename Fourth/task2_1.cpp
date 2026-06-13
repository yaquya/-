// task2_1.cpp
#include <iostream>
#include <omp.h>
#include <cstdlib>
#include <ctime>
#include <float.h>

using namespace std;

int main() {
    int m = 5;
    int n = 5;
    
    cout << "=== TASK 2.1 ===" << endl;
    cout << "Matrix size: " << m << " x " << n << endl;
    
    // СОЗДАЁМ МАТРИЦУ
    double** A = new double*[m];
    for (int i = 0; i < m; i++) {
        A[i] = new double[n];
        for (int j = 0; j < n; j++) {
            A[i][j] = rand() % 100;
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
    
    double global_min = DBL_MAX;  // очень большое число
    double global_max = -DBL_MAX; // очень маленькое число
    
    // ПАРАЛЛЕЛЬНЫЙ ПОИСК MIN И MAX
    #pragma omp parallel
    {
        double local_min = DBL_MAX;
        double local_max = -DBL_MAX;
        
        #pragma omp for
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (A[i][j] < local_min) local_min = A[i][j];
                if (A[i][j] > local_max) local_max = A[i][j];
            }
        }
        
        // ОБЪЕДИНЯЕМ РЕЗУЛЬТАТЫ
        #pragma omp critical
        {
            if (local_min < global_min) global_min = local_min;
            if (local_max > global_max) global_max = local_max;
        }
    }
    
    cout << "\nMinimum element = " << global_min << endl;
    cout << "Maximum element = " << global_max << endl;
    
    // ЧИСТКА
    for (int i = 0; i < m; i++) delete[] A[i];
    delete[] A;
    
    system("pause");
    return 0;
}