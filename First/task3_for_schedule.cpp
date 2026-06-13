#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#define CHUNK 100
#define NMAX 100000
main()
{
    int i, n, chunk, tid;
    float a[NMAX], b[NMAX], c[NMAX];
    double start = omp_get_wtime();
    for (i=0; i < NMAX; i++){
        a[i] = i*1.0; b[i] = i*1.0; };
        n = NMAX; chunk = CHUNK;
        #pragma omp parallel shared(a,b,c,n,chunk) private(i)
        #pragma omp for schedule(static,chunk) nowait
        for (i=0; i < n; i++) {
        c[i] = a[i] + b[i];
        tid = omp_get_thread_num();
        printf("counted from %d\n", tid);
    }
    double end = omp_get_wtime();
    printf("Time: %f sec\n", end - start);
    system("pause");
    return 0;
}
