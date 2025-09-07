#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main()
{
    int n_clothing, n_gaming, n_grocery, n_stationary;
    int i;

    // Take input sizes
    printf("Enter number of clothing items: ");
    scanf("%d", &n_clothing);
    double *clothing = (double *)malloc(n_clothing * sizeof(double));
    printf("Enter prices of %d clothing items:\n", n_clothing);
    for (i = 0; i < n_clothing; i++)
        scanf("%lf", &clothing[i]);

    printf("Enter number of gaming items: ");
    scanf("%d", &n_gaming);
    double *gaming = (double *)malloc(n_gaming * sizeof(double));
    printf("Enter prices of %d gaming items:\n", n_gaming);
    for (i = 0; i < n_gaming; i++)
        scanf("%lf", &gaming[i]);

    printf("Enter number of grocery items: ");
    scanf("%d", &n_grocery);
    double *grocery = (double *)malloc(n_grocery * sizeof(double));
    printf("Enter prices of %d grocery items:\n", n_grocery);
    for (i = 0; i < n_grocery; i++)
        scanf("%lf", &grocery[i]);

    printf("Enter number of stationary items: ");
    scanf("%d", &n_stationary);
    double *stationary = (double *)malloc(n_stationary * sizeof(double));
    printf("Enter prices of %d stationary items:\n", n_stationary);
    for (i = 0; i < n_stationary; i++)
        scanf("%lf", &stationary[i]);

    double total_amount = 0.0;

// Parallel bill calculation
#pragma omp parallel
    {
        double section_sum = 0.0;

#pragma omp sections reduction(+ : total_amount)
        {
#pragma omp section
            { // Clothing section
                section_sum = 0.0;
                for (int i = 0; i < n_clothing; i++)
                    section_sum += clothing[i];
                total_amount += section_sum;
            }

#pragma omp section
            { // Gaming section
                section_sum = 0.0;
                for (int i = 0; i < n_gaming; i++)
                    section_sum += gaming[i];
                total_amount += section_sum;
            }

#pragma omp section
            { // Grocery section
                section_sum = 0.0;
                for (int i = 0; i < n_grocery; i++)
                    section_sum += grocery[i];
                total_amount += section_sum;
            }

#pragma omp section
            { // Stationary section
                section_sum = 0.0;
                for (int i = 0; i < n_stationary; i++)
                    section_sum += stationary[i];
                total_amount += section_sum;
            }
        }
    }

    printf("\nTotal bill amount to be paid: Rs %.2lf\n", total_amount);

    // Free memory
    free(clothing);
    free(gaming);
    free(grocery);
    free(stationary);

    return 0;
}
