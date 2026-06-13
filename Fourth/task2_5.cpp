// task2_5.cpp
#include <iostream>
#include <omp.h>

using namespace std;

int main() {
    int k = 7;  // строки
    int n = 7;  // столбцы (квадратная для простоты)
    
    cout << "=== TASK 2.5 ===" << endl;
    cout << "Matrix size: " << k << " x " << n << endl;
    
    // СОЗДАЁМ МАТРИЦУ
    int** M = new int*[k];
    for (int i = 0; i < k; i++) {
        M[i] = new int[n]();
    }
    
    // ЗАПОЛНЯЕМ ОКАЙМЛЕНИЯМИ
    // Принцип: каждый элемент получает значение = минимальное расстояние до края + 1
    // То есть:
    // - Наружный периметр: min(i, j, k-1-i, n-1-j) = 0 → значение 1
    // - Следующий слой: = 1 → значение 2
    // - И так далее...
    
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < n; j++) {
            // Расстояние до каждого из четырёх краёв
            int dist_up = i;
            int dist_down = k - 1 - i;
            int dist_left = j;
            int dist_right = n - 1 - j;
            
            // Берём минимальное расстояние до любого края
            int min_dist = dist_up;
            if (dist_down < min_dist) min_dist = dist_down;
            if (dist_left < min_dist) min_dist = dist_left;
            if (dist_right < min_dist) min_dist = dist_right;
            
            // Значение = минимальное расстояние + 1
            M[i][j] = min_dist + 1;
        }
    }
    
    // ВЫВОДИМ МАТРИЦУ
    cout << "\nMatrix with layers (1=outermost, 2=next, ...):" << endl;
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < n; j++) {
            cout << M[i][j] << " ";
        }
        cout << endl;
    }
    
    // ЧИСТКА
    for (int i = 0; i < k; i++) delete[] M[i];
    delete[] M;
    
    system("pause");
    return 0;
}