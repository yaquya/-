// task3_1.cpp
#include <iostream>
#include <omp.h>
#include <cmath>

using namespace std;

// Подынтегральная функция
double f(double x) {
    return x * x;  // ∫ x² dx = x³/3, от 0 до 2 = 8/3 ≈ 2.6667
}

int main() {
    double a = 0.0;   // нижний предел
    double b = 2.0;   // верхний предел
    int n = 1000000;  // количество прямоугольников
    
    cout << "=== TASK 3.1: RECTANGLE METHOD (LEFT AND RIGHT) ===" << endl;
    cout << "f(x) = x^2" << endl;
    cout << "Integral from " << a << " to " << b << " = " << (b*b*b/3.0) << " (exact)" << endl;
    cout << "Number of rectangles: " << n << endl;
    
    double h = (b - a) / n;  // ширина прямоугольника
    
    // МЕТОД ЛЕВЫХ ПРЯМОУГОЛЬНИКОВ
    // Берём значение функции в ЛЕВОМ конце каждого отрезка
    double left_sum = 0.0;
    
    #pragma omp parallel for reduction(+:left_sum)
    for (int i = 0; i < n; i++) {
        double x = a + i * h;           // ЛЕВЫЙ конец
        left_sum += f(x) * h;
    }
    
    // МЕТОД ПРАВЫХ ПРЯМОУГОЛЬНИКОВ
    // Берём значение функции в ПРАВОМ конце каждого отрезка
    double right_sum = 0.0;
    
    #pragma omp parallel for reduction(+:right_sum)
    for (int i = 1; i <= n; i++) {
        double x = a + i * h;           // ПРАВЫЙ конец
        right_sum += f(x) * h;
    }
    
    cout << "\nLeft rectangles method:  " << left_sum << endl;
    cout << "Right rectangles method: " << right_sum << endl;
    cout << "\nError (left):  " << fabs(left_sum - (b*b*b/3.0)) << endl;
    cout << "Error (right): " << fabs(right_sum - (b*b*b/3.0)) << endl;
    
    system("pause");
    return 0;
}