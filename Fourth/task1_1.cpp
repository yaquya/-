#include <iostream>
#include <omp.h>

using namespace std;

int main() {
    int n = 5;  // заданное число
    
    cout << "=== TASK 1.1 ===" << endl;
    cout << "n = " << n << endl;
    
    int global_sum = 0;  // общая сумма
    
    // Параллельная область
    #pragma omp parallel
    {
        int threadID = omp_get_thread_num();  // i - номер нити
        
        // Вычисляем n * (i+1) (так как нити нумеруются с 0)
        // Если нити с 0, то i+1 чтобы было 1, 2, 3...
        int value = n * (threadID + 1);
        
        cout << "Thread " << threadID << ": n * " << (threadID + 1) 
             << " = " << value << endl;
        
        // Суммируем все значения (нужна редукция)
        #pragma omp atomic
        global_sum += value;
    }
    
    cout << "SUM of all values = " << global_sum << endl;
    
    system("pause");
    return 0;
}