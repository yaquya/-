#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
// константа размерности
#define NMAX 1000
main () {
    // определение числовых переменных
    int i, n, tid;
    // объявление переменных с плавающей точкой
    float a[NMAX], b[NMAX], c[NMAX];
    double start = omp_get_wtime();
    // цикл
    for (i=0; i < NMAX; i++)
    a[i] = b[i] = i * 1.0;
    n = NMAX;
    // создание параллельной области с переменными
    #pragma omp parallel shared(a,b,c,n) private(i)
    {
        // создание секций
        #pragma omp sections nowait
        {
        #pragma omp section
        for (i=0; i < n/4; i++) {
            c[i] = a[i] + b[i];
            tid = omp_get_thread_num();
            printf("counted from %d\n", tid);
        }
        
        #pragma omp section
        for (i=n/4; i < 2*n/4; i++) {
            c[i] = a[i] + b[i];
            tid = omp_get_thread_num();
            printf("counted from %d\n", tid);
        }
        
        #pragma omp section
        for (i=2*n/4; i < 3*n/4; i++) {
            c[i] = a[i] + b[i];
            tid = omp_get_thread_num();
            printf("counted from %d\n", tid);
        }
        #pragma omp section
        for (i=3*n/4; i < n; i++) {
            c[i] = a[i] + b[i];
            tid = omp_get_thread_num();
            printf("counted from %d\n", tid);
        }
        } // end of sections
    } // end of parallel section
    double end = omp_get_wtime();
    printf("Time: %f sec\n", end - start);
    system("pause");
    return 0;
}