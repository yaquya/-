#include <omp.h>
#include <stdio.h>
#include <math.h>

// Подынтегральная функция
double f(double x) {
    return 4.0 / (1.0 + x * x);
}
double compute_integral(double a, double b, int n) {
    // шаг интегрирования
    double h = (b - a) / n;          
     // общая сумма (результат) 
    double total_sum = 0.0;          
    
    int n1 = n / 4;                  
    int n2 = n / 4;                   
    int n3 = n / 4;                   
    int n4 = n - n1 - n2 - n3;        
    
    // parallel sections + reduction
    // - parallel sections: создаёт параллельные секции
    // - reduction(+:total_sum): автоматически суммирует результаты из секций
    #pragma omp parallel sections reduction(+:total_sum)
    {
        #pragma omp section
        {
            double local_sum = 0.0;
            
            // parallel for + reduction внутри секции
            // распараллеливает цикл и суммирует локальные результаты
            #pragma omp parallel for reduction(+:local_sum)
            for (int i = 0; i < n1; i++) {
                // середина прямоугольника
                double x = a + (i + 0.5) * h;      
                // накопление суммы
                local_sum += f(x);                  
            }
            // reduction автоматически добавит в общую сумму
            total_sum += local_sum;  
        }
        
        #pragma omp section
        {
            double local_sum = 0.0;
            
            #pragma omp parallel for reduction(+:local_sum)
            for (int i = n1; i < n1 + n2; i++) {
                double x = a + (i + 0.5) * h;
                local_sum += f(x);
            }
            
            total_sum += local_sum;
        }
        
        #pragma omp section
        {
            double local_sum = 0.0;
            
            #pragma omp parallel for reduction(+:local_sum)
            for (int i = n1 + n2; i < n1 + n2 + n3; i++) {
                double x = a + (i + 0.5) * h;
                local_sum += f(x);
            }
            
            total_sum += local_sum;
        }
        
        #pragma omp section
        {
            double local_sum = 0.0;
            
            #pragma omp parallel for reduction(+:local_sum)
            for (int i = n1 + n2 + n3; i < n; i++) {
                double x = a + (i + 0.5) * h;
                local_sum += f(x);
            }
            
            total_sum += local_sum;
        }
    }
    
    // Умножаем сумму значений функции на шаг = значение интеграла
    return total_sum * h;
}

int main() {
    
    double a = 0.0;
    double b = 1.0;
    // 10 миллионов интервалов для точности
    int n = 10000000;  
    
    printf("================================================================\n");
    printf("NUMERICAL CALCULATION OF A DEFINITE INTEGRAL\n");
    printf("================================================================\n");
    printf("Function: f(x) = 4 / (1 + x^2)\n");
    printf("Integral: ∫₀¹ f(x) dx = π ≈ 3.141592653589793\n");
    printf("Method: rectangle method (midpoint)\n");
    printf("Number of intervals: %d\n", n);
    printf("================================================================\n\n");
    
    printf("   (sections + parallel for + reduction)\n\n");
    
    double start = omp_get_wtime();
    double result = compute_integral(a, b, n);
    double end = omp_get_wtime();
    
    double error = fabs(result - M_PI);
    
    printf("Result: %.15f\n", result);
    printf("Absolute error: %.2e\n", error);
    printf("Execution time: %.4f seconds\n", end - start);
    
    printf("\n");
    
    system("pause");
    return 0;
}