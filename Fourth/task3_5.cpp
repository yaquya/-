// task3_5.cpp
#include <iostream>
#include <omp.h>
#include <cmath>

using namespace std;

// Подынтегральная функция
double f(double x) {
    return x * x;
}

// Точное значение интеграла
double exactIntegral(double a, double b) {
    return (b*b*b - a*a*a) / 3.0;
}

int main() {
    double a = 0.0;
    double b = 2.0;
    
    cout << "=== TASK 3.5: GAUSS QUADRATURE ===" << endl;
    cout << "f(x) = x^2" << endl;
    cout << "Integral from " << a << " to " << b << " = " << exactIntegral(a, b) << " (exact)" << endl;
    
    // Количество интервалов разбиения (на каждый интервал применяем квадратуру Гаусса)
    int n = 1000;
    double h = (b - a) / n;
    
    // УЗЛЫ И ВЕСА ДЛЯ КВАДРАТУРЫ ГАУССА (5 узлов)
    // Узлы xi и веса wi для интервала [-1, 1]
    // Потом отображаем на наш интервал: x = (b-a)/2 * xi + (b+a)/2
    
    int gauss_nodes = 5;
    double xi[] = { -0.906179845938664, -0.538469310105683, 0.0, 
                     0.538469310105683, 0.906179845938664 };
    double wi[] = { 0.236926885056189, 0.478628670499366, 0.568888888888889,
                    0.478628670499366, 0.236926885056189 };
    
    double integral = 0.0;
    
    // РАСПАРАЛЛЕЛИВАЕМ ПО ИНТЕРВАЛАМ
    #pragma omp parallel for reduction(+:integral)
    for (int k = 0; k < n; k++) {
        double x_left = a + k * h;      // левый конец интервала
        double x_right = x_left + h;    // правый конец интервала
        double mid = (x_left + x_right) / 2.0;    // середина
        double half_len = (x_right - x_left) / 2.0;  // половина длины
        
        double local_sum = 0.0;
        
        // Применяем квадратуру Гаусса на текущем интервале
        for (int g = 0; g < gauss_nodes; g++) {
            // Отображаем узел из [-1,1] на [x_left, x_right]
            double x = mid + half_len * xi[g];
            local_sum += wi[g] * f(x);
        }
        
        integral += local_sum * half_len;
    }
    
    double exact = exactIntegral(a, b);
    
    cout << "\nGauss quadrature result: " << integral << endl;
    cout << "Error: " << fabs(integral - exact) << endl;
    cout << "\nNOTE: Gauss method is much more accurate than simple rectangles" << endl;
    cout << "with the same number of intervals!" << endl;
    
    system("pause");
    return 0;
}