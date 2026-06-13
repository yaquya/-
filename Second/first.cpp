#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>

double serial_time = 0.0;
double parallel_time = 0.0;

void ProcessInit(double** pMatrix, double** pVector, double** pResult, int Size) {
    // Выделение памяти под матрицу (Size x Size)
    *pMatrix = (double*)malloc(Size * Size * sizeof(double));
    // Выделение памяти под вектор (Size элементов)
    *pVector = (double*)malloc(Size * sizeof(double));
    // Выделение памяти под вектор результата (Size элементов)
    *pResult = (double*)malloc(Size * sizeof(double));
    
    // Ввод матрицы
    printf("\nEnter matrix elements (%d x %d):\n", Size, Size);
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++) {
            printf("A[%d][%d] = ", i, j);
            scanf("%lf", &(*pMatrix)[i * Size + j]);
        }
    }
    
    // Ввод вектора
    printf("\nEnter vector elements (%d):\n", Size);
    for (int i = 0; i < Size; i++) {
        printf("b[%d] = ", i);
        scanf("%lf", &(*pVector)[i]);
    }
    
    // Инициализация вектора результата нулями
    for (int i = 0; i < Size; i++) {
        (*pResult)[i] = 0.0;
    }
    
    printf("\nInitialization completed.\n");
}

void ProcessTerminate(double* pMatrix, double* pVector, double* pResult, int Size) {
    free(pMatrix);
    free(pVector);
    free(pResult);
    printf("Memory freed. Program terminated.\n");
}

void SerialProduct(double* pMatrix, double* pVector, double* pResult, int Size) {
    clock_t start = clock();
    
    for (int i = 0; i < Size; i++) {
        double sum = 0.0;
        for (int j = 0; j < Size; j++) {
            sum += pMatrix[i * Size + j] * pVector[j];
        }
        pResult[i] = sum;
    }
    
    clock_t end = clock();
    serial_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Serial time: %.6f sec\n", serial_time);
}

void ParallelProduct(double* pMatrix, double* pVector, double* pResult, int Size) {
    double start = omp_get_wtime();
    
    #pragma omp parallel for
    for (int i = 0; i < Size; i++) {
        double sum = 0.0;
        for (int j = 0; j < Size; j++) {
            sum += pMatrix[i * Size + j] * pVector[j];
        }
        pResult[i] = sum;
    }
    
    double end = omp_get_wtime();
    parallel_time = end - start;
    printf("Parallel time: %.6f sec\n", parallel_time);
}

int main() {
    double* pMatrix;
    double* pVector;
    double* pResult;
    int Size;
    
    printf("Enter matrix size: ");
    scanf("%d", &Size);
    
    ProcessInit(&pMatrix, &pVector, &pResult, Size);
    
    SerialProduct(pMatrix, pVector, pResult, Size);
    
    // Вывод результата последовательного умножения
    printf("\nResult vector (sequential):\n");
    for (int i = 0; i < Size; i++) {
        printf("c[%d] = %.6f\n", i, pResult[i]);
    }
    
    ParallelProduct(pMatrix, pVector, pResult, Size);
    
    // Вывод результата параллельного умножения
    printf("\nResult vector (parallel):\n");
    for (int i = 0; i < Size; i++) {
        printf("c[%d] = %.6f\n", i, pResult[i]);
    }
    
    ProcessTerminate(pMatrix, pVector, pResult, Size);
    
    system("pause");
    return 0;
}