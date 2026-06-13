#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>
#include <math.h>

double serial_time = 0.0;
double rows_time = 0.0;
double blocks_time = 0.0;

void MatrixInit(double** pA, double** pB, double** pC, int Size) {
    *pA = (double*)malloc(Size * Size * sizeof(double));
    *pB = (double*)malloc(Size * Size * sizeof(double));
    *pC = (double*)malloc(Size * Size * sizeof(double));
    
    for (int i = 0; i < Size * Size; i++) {
        (*pA)[i] = (double)rand() / RAND_MAX;
        (*pB)[i] = (double)rand() / RAND_MAX;
        (*pC)[i] = 0.0;
    }
}

void MatrixTerminate(double* pA, double* pB, double* pC, int Size) {
    free(pA);
    free(pB);
    free(pC);
}

// Последовательное умножение матриц
void SerialMatrixMul(double* pA, double* pB, double* pC, int Size) {
    clock_t start = clock();
    
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++) {
            double sum = 0.0;
            for (int k = 0; k < Size; k++) {
                sum += pA[i * Size + k] * pB[k * Size + j];
            }
            pC[i * Size + j] = sum;
        }
    }
    
    clock_t end = clock();
    serial_time = (double)(end - start) / CLOCKS_PER_SEC * 1000;
}

// Параллельное умножение: разложение по строкам
void ParallelMatrixMulRows(double* pA, double* pB, double* pC, int Size) {
    double start = omp_get_wtime();
    
    #pragma omp parallel for
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++) {
            double sum = 0.0;
            for (int k = 0; k < Size; k++) {
                sum += pA[i * Size + k] * pB[k * Size + j];
            }
            pC[i * Size + j] = sum;
        }
    }
    
    double end = omp_get_wtime();
    rows_time = (end - start) * 1000;
}

// Параллельное умножение: блочное разбиение
void ParallelMatrixMulBlocks(double* pA, double* pB, double* pC, int Size) {
    double start = omp_get_wtime();
    
    int GridThreadsNum = 4;
    int GridSize = (int)sqrt((double)GridThreadsNum);
    int BlockSize = Size / GridSize;
    
    for (int i = 0; i < Size * Size; i++) {
        pC[i] = 0.0;
    }
    
    omp_set_num_threads(GridThreadsNum);
    
    #pragma omp parallel
    {
        int ThreadID = omp_get_thread_num();
        int row_start = (ThreadID / GridSize) * BlockSize;
        int col_start = (ThreadID % GridSize) * BlockSize;
        
        for (int i = row_start; i < row_start + BlockSize; i++) {
            for (int j = col_start; j < col_start + BlockSize; j++) {
                double sum = 0.0;
                for (int k = 0; k < Size; k++) {
                    sum += pA[i * Size + k] * pB[k * Size + j];
                }
                pC[i * Size + j] = sum;
            }
        }
    }
    
    double end = omp_get_wtime();
    blocks_time = (end - start) * 1000;
}

// Запись результатов в файл
void SaveResultsToFile(int Size) {
    FILE* f = fopen("matrix_mul_results.txt", "a");
    if (f == NULL) {
        return;
    }
    fprintf(f, "%d\t%.2f\t%.2f\t%.2f\n", Size, serial_time, rows_time, blocks_time);
    fclose(f);
}

int main() {
    double* pA;
    double* pB;
    double* pC;
    int sizes[] = {500, 1000, 1500};
    int num_sizes = 3;
    
    // Очищаем файл перед записью
    FILE* f = fopen("matrix_mul_results.txt", "w");
    if (f != NULL) {
        fprintf(f, "Размер\tSerial(ms)\tRows(ms)\tBlocks(ms)\n");
        fclose(f);
    }
    
    for (int s = 0; s < num_sizes; s++) {
        int Size = sizes[s];
        
        MatrixInit(&pA, &pB, &pC, Size);
        
        SerialMatrixMul(pA, pB, pC, Size);
        ParallelMatrixMulRows(pA, pB, pC, Size);
        ParallelMatrixMulBlocks(pA, pB, pC, Size);
        
        printf("%d\t%.2f\t\t%.2f\t\t%.2f\n", Size, serial_time, rows_time, blocks_time);
        
        SaveResultsToFile(Size);
        MatrixTerminate(pA, pB, pC, Size);
    }
    
    system("pause");
    return 0;
}