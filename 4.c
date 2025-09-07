#include <stdio.h>
#include <omp.h>

#define MAX 50 // Maximum Fibonacci numbers

int fibSeries[MAX]; // Shared array
int n;              // Limit (number of terms)
int countReady = 0; // Shared counter for synchronization

int main()
{
    printf("Enter the number of Fibonacci terms: ");
    scanf("%d", &n);
    if (n > MAX)
        n = MAX; // prevent overflow

// Parallel region with 2 threads
#pragma omp parallel sections shared(fibSeries, countReady, n)
    {
// Section 1: Fibonacci Generator
#pragma omp section
        {
            fibSeries[0] = 0;
            fibSeries[1] = 1;

            // Generate series
            for (int i = 2; i < n; i++)
            {
                fibSeries[i] = fibSeries[i - 1] + fibSeries[i - 2];

// Synchronize: mark progress
#pragma omp atomic write
                countReady = i;
            }

// Final update
#pragma omp atomic write
            countReady = n;
        }

// Section 2: Printer
#pragma omp section
        {
            int printed = 0;

            while (printed < n)
            {
                int available;
#pragma omp atomic read
                available = countReady;

                // Print numbers as they become available
                while (printed < available)
                {
                    printf("%d ", fibSeries[printed]);
                    printed++;
                }
            }
            printf("\n");
        }
    } // End parallel sections

    return 0;
}