// work3_jacobi.cpp
#include <iostream>
#include <cstdlib>
#include <cmath>
#include <omp.h>
#include <ctime>

using namespace std;

double serial_time = 0.0;
double parallel_time = 0.0;

void CopyArrayParallel(double* dest, double* src, int Size) {
    #pragma omp parallel for
    for (int i = 0; i < Size; i++) {
        dest[i] = src[i];
    }
}

void CopyArraySerial(double* dest, double* src, int Size) {
    for (int i = 0; i < Size; i++) {
        dest[i] = src[i];
    }
}

double MaxDifferenceParallel(double* X, double* X_last, int Size) {
    double maxDiff = 0.0;
    
    #pragma omp parallel for reduction(max:maxDiff)
    for (int i = 0; i < Size; i++) {
        double diff = fabs(X[i] - X_last[i]);
        if (diff > maxDiff) {
            maxDiff = diff;
        }
    }
    
    return maxDiff;
}

double MaxDifferenceSerial(double* X, double* X_last, int Size) {
    double maxDiff = 0.0;
    
    for (int i = 0; i < Size; i++) {
        double diff = fabs(X[i] - X_last[i]);
        if (diff > maxDiff) {
            maxDiff = diff;
        }
    }
    
    return maxDiff;
}

void JacobiSerial(double* A, double* B, double* X, int Size, double Epsilon, int& IterCount) {
    double* X_last = new double[Size];
    
    for (int i = 0; i < Size; i++) {
        X_last[i] = B[i] / A[i * Size + i];
        X[i] = X_last[i];
    }
    
    double maxDifference;
    int iteration = 0;
    
    do {
        CopyArraySerial(X_last, X, Size);
        
        for (int i = 0; i < Size; i++) {
            double sum = B[i];
            for (int j = 0; j < Size; j++) {
                if (i != j) {
                    sum -= A[i * Size + j] * X_last[j];
                }
            }
            X[i] = sum / A[i * Size + i];
        }
        
        maxDifference = MaxDifferenceSerial(X, X_last, Size);
        iteration++;
        
    } while (maxDifference > Epsilon && iteration < 10000);
    
    IterCount = iteration;
    delete[] X_last;
}

void JacobiParallel(double* A, double* B, double* X, int Size, double Epsilon, int& IterCount) {
    double* X_last = new double[Size];
    
    #pragma omp parallel for
    for (int i = 0; i < Size; i++) {
        X_last[i] = B[i] / A[i * Size + i];
        X[i] = X_last[i];
    }
    
    double maxDifference;
    int iteration = 0;
    
    do {
        CopyArrayParallel(X_last, X, Size);
        
        #pragma omp parallel for
        for (int i = 0; i < Size; i++) {
            double sum = B[i];
            for (int j = 0; j < Size; j++) {
                if (i != j) {
                    sum -= A[i * Size + j] * X_last[j];
                }
            }
            X[i] = sum / A[i * Size + i];
        }
        
        maxDifference = MaxDifferenceParallel(X, X_last, Size);
        iteration++;
        
    } while (maxDifference > Epsilon && iteration < 10000);
    
    IterCount = iteration;
    delete[] X_last;
}
void InitSystem(double** A, double** B, int Size) {
    *A = new double[Size * Size];
    *B = new double[Size];
    
    for (int i = 0; i < Size; i++) {
        double rowSum = 0.0;
        for (int j = 0; j < Size; j++) {
            if (i == j) {
                (*A)[i * Size + j] = (double)(rand() % 100 + 50);
            } else {
                (*A)[i * Size + j] = (double)(rand() % 10);
                rowSum += fabs((*A)[i * Size + j]);
            }
        }
        if ((*A)[i * Size + i] <= rowSum) {
            (*A)[i * Size + i] = rowSum + (double)(rand() % 20 + 10);
        }
        (*B)[i] = (double)(rand() % 100);
    }
}

int main() {
    double* A;
    double* B;
    double* X_serial;
    double* X_parallel;
    int sizes[] = {500,1000,1500,2000};
    double Epsilon = 0.0001;
    
    printf("=== WORK 3: JACOBI METHOD ===\n");
    printf("Epsilon: %f\n", Epsilon);
    printf("-------------------------------------------------------------\n");
    printf("Size\tSerial(ms)\tParallel(ms)\tSpeedup\tIterations\n");
    printf("-------------------------------------------------------------\n");
    
    srand(42);
    
    for (int s = 0; s < 4; s++) {
        int Size = sizes[s];
        
        InitSystem(&A, &B, Size);
        X_serial = new double[Size]();
        X_parallel = new double[Size]();
        
        int serialIter = 0, parallelIter = 0;
        
        double start_s = omp_get_wtime();
        JacobiSerial(A, B, X_serial, Size, Epsilon, serialIter);
        double end_s = omp_get_wtime();
        serial_time = (end_s - start_s) * 1000;
        
        double start_p = omp_get_wtime();
        JacobiParallel(A, B, X_parallel, Size, Epsilon, parallelIter);
        double end_p = omp_get_wtime();
        parallel_time = (end_p - start_p) * 1000;
        
        printf("%d\t%.2f\t\t%.2f\t\t%.2fx\t%d/%d\n", 
               Size, serial_time, parallel_time, 
               serial_time / parallel_time, serialIter, parallelIter);
        
        delete[] A;
        delete[] B;
        delete[] X_serial;
        delete[] X_parallel;
    }
    
    printf("-------------------------------------------------------------\n");
    system("pause");
    return 0;
}