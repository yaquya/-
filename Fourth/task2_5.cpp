#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    int n = 10;
    
    double* a = new double[n];
    double* a_new = new double[n];
    
    // Заполняем
    srand(42);
    for (int i = 0; i < n; i++) {
        a[i] = rand() % 20;
        cout << a[i] << " ";
    }
    cout << endl;
    
    // Формулы (без всяких pragma)
    a_new[0] = (a[0] + a[1]) / 2.0;
    
    for (int i = 1; i < n-1; i++) {
        a_new[i] = (a[i-1] + 2*a[i] + a[i+1]) / 4.0;
    }
    
    a_new[n-1] = (a[n-2] + a[n-1]) / 2.0;
    
    // Вывод
    for (int i = 0; i < n; i++) {
        cout << a_new[i] << " ";
    }
    cout << endl;
    
    delete[] a;
    delete[] a_new;
    
    system("pause");
    return 0;
}