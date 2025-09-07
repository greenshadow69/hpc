#include <stdio.h>
#include <omp.h>

int main()
{
    long num_steps = 1000000000; // number of intervals
    double step, x, sum = 0.0;
    double start_time, end_time;

    step = 1.0 / (double)num_steps; // initialize step

    start_time = omp_get_wtime();

#pragma omp parallel for private(x) reduction(+ : sum)
    for (long i = 0; i < num_steps; i++)
    {
        x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x); // correct formula for π
    }

    double pi = step * sum;

    end_time = omp_get_wtime();

    printf("Approximated pi = %.15f\n", pi);
    printf("Time taken = %f seconds\n", end_time - start_time);

    return 0;
}
