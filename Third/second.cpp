// work3_seidel.cpp
#include <iostream>
#include <cstdlib>
#include <cmath>
#include <omp.h>
#include <ctime>

using namespace std;

double jacobi_time = 0.0;
double seidel_time = 0.0;

// Parallel Jacobi method (for comparison)
void JacobiParallel(double* A, double* B, double* X, int Size, double Epsilon, int& IterCount) {
    double* X_last = new double[Size];
    
    #pragma omp parallel for
    for (int i = 0; i < Size; i++) {
        X_last[i] = B[i] / A[i * Size + i];
        X[i] = X_last[i];
    }
    
    double maxDifference;
    int iteration = 1;
    
    do {
        if (iteration > 1) {
            #pragma omp parallel for
            for (int i = 0; i < Size; i++) {
                X_last[i] = X[i];
            }
        }
        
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
        
        maxDifference = 0.0;
        #pragma omp parallel for reduction(max:maxDifference)
        for (int i = 0; i < Size; i++) {
            double diff = fabs(X[i] - X_last[i]);
            if (diff > maxDifference) maxDifference = diff;
        }
        
        iteration++;
    } while (maxDifference > Epsilon);
    
    IterCount = iteration;
    delete[] X_last;
}

// Parallel Seidel method (uses updated values)
void SeidelParallel(double* A, double* B, double* X, int Size, double Epsilon, int& IterCount) {
    double* X_old = new double[Size];
    
    #pragma omp parallel for
    for (int i = 0; i < Size; i++) {
        X[i] = B[i] / A[i * Size + i];
        X_old[i] = X[i];
    }
    
    double maxDifference;
    int iteration = 1;
    
    do {
        #pragma omp parallel for
        for (int i = 0; i < Size; i++) {
            double sum = B[i];
            for (int j = 0; j < Size; j++) {
                if (i != j) {
                    sum -= A[i * Size + j] * X[j];  // Use already updated X[j]
                }
            }
            X[i] = sum / A[i * Size + i];
        }
        
        maxDifference = 0.0;
        #pragma omp parallel for reduction(max:maxDifference)
        for (int i = 0; i < Size; i++) {
            double diff = fabs(X[i] - X_old[i]);
            if (diff > maxDifference) maxDifference = diff;
            X_old[i] = X[i];
        }
        
        iteration++;
    } while (maxDifference > Epsilon);
    
    IterCount = iteration;
    delete[] X_old;
}

// Sequential Seidel method
void SeidelSerial(double* A, double* B, double* X, int Size, double Epsilon, int& IterCount) {
    double* X_old = new double[Size];
    
    for (int i = 0; i < Size; i++) {
        X[i] = B[i] / A[i * Size + i];
        X_old[i] = X[i];
    }
    
    double maxDifference;
    int iteration = 1;
    
    do {
        for (int i = 0; i < Size; i++) {
            double sum = B[i];
            for (int j = 0; j < Size; j++) {
                if (i != j) {
                    sum -= A[i * Size + j] * X[j];
                }
            }
            X[i] = sum / A[i * Size + i];
        }
        
        maxDifference = 0.0;
        for (int i = 0; i < Size; i++) {
            double diff = fabs(X[i] - X_old[i]);
            if (diff > maxDifference) maxDifference = diff;
            X_old[i] = X[i];
        }
        
        iteration++;
    } while (maxDifference > Epsilon);
    
    IterCount = iteration;
    delete[] X_old;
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
    double* X_jacobi;
    double* X_seidel;
    int sizes[] = {500, 1000, 1500, 2000};
    double Epsilon = 0.0001;
    
    cout << "=== WORK 3: COMPARISON OF JACOBI AND SEIDEL METHODS ===" << endl;
    cout << "Epsilon: " << Epsilon << endl;
    cout << "--------------------------------------------------------------------------------" << endl;
    cout << "Size\t\tJacobi(ms)\tSeidel(ms)\tSpeedup\t\tIterations(Jacobi/Seidel)" << endl;
    cout << "--------------------------------------------------------------------------------" << endl;
    
    srand(42);
    
    for (int s = 0; s < 4; s++) {
        int Size = sizes[s];
        
        InitSystem(&A, &B, Size);
        X_jacobi = new double[Size]();
        X_seidel = new double[Size]();
        
        int jacobiIter = 0, seidelIter = 0;
        
        // Jacobi method
        double start = omp_get_wtime();
        JacobiParallel(A, B, X_jacobi, Size, Epsilon, jacobiIter);
        double end = omp_get_wtime();
        jacobi_time = (end - start) * 1000;
        
        // Seidel method
        start = omp_get_wtime();
        SeidelParallel(A, B, X_seidel, Size, Epsilon, seidelIter);
        end = omp_get_wtime();
        seidel_time = (end - start) * 1000;
        
        cout << Size << "\t\t" << jacobi_time << "\t\t" << seidel_time << "\t\t"
             << jacobi_time / seidel_time << "x\t\t" << jacobiIter << "/" << seidelIter << endl;
        
        delete[] A;
        delete[] B;
        delete[] X_jacobi;
        delete[] X_seidel;
    }
    
    cout << "--------------------------------------------------------------------------------" << endl;
    cout << "\nCONCLUSION: The Seidel method converges faster than Jacobi" << endl;
    cout << "because it uses already updated values in the current iteration." << endl;
    
    system("pause");
    return 0;
}