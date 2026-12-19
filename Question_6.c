//C program to simulate Bankers Algorithm for Deadlock Avoidance. 
#include <stdio.h>

int main()
{
    int n, m;
    int allocation[10][10], max[10][10];
    int need[10][10], available[10];
    int work[10], finish[10];
    int safeSequence[10];

    int i, j, k;
    int count = 0;
    int found;

    // Input number of processes
    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input number of resources
    printf("Enter number of resources: ");
    scanf("%d", &m);

    // Input Allocation Matrix
    printf("\nEnter Allocation Matrix:\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d: ", i);

        for(j = 0; j < m; j++)
        {
            scanf("%d", &allocation[i][j]);
        }
    }

    // Input Maximum Matrix
    printf("\nEnter Maximum Matrix:\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d: ", i);

        for(j = 0; j < m; j++)
        {
            scanf("%d", &max[i][j]);
        }
    }

    // Input Available Resources
    printf("\nEnter Available Resources:\n");

    for(j = 0; j < m; j++)
    {
        scanf("%d", &available[j]);
    }

    // Calculate Need Matrix
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < m; j++)
        {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    // Initialize Work
    for(j = 0; j < m; j++)
    {
        work[j] = available[j];
    }

    // Initialize Finish
    for(i = 0; i < n; i++)
    {
        finish[i] = 0;
    }

    // Safety Algorithm
    while(count < n)
    {
        found = 0;

        for(i = 0; i < n; i++)
        {
            if(finish[i] == 0)
            {
                int possible = 1;

                for(j = 0; j < m; j++)
                {
                    if(need[i][j] > work[j])
                    {
                        possible = 0;
                        break;
                    }
                }

                if(possible == 1)
                {
                    for(k = 0; k < m; k++)
                    {
                        work[k] = work[k] + allocation[i][k];
                    }

                    safeSequence[count] = i;
                    count++;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if(found == 0)
        {
            break;
        }
    }

    // Display Need Matrix
    printf("\n---------------------------------------------\n");
    printf("Need Matrix\n");
    printf("---------------------------------------------\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t", i);

        for(j = 0; j < m; j++)
        {
            printf("%d ", need[i][j]);
        }

        printf("\n");
    }

    printf("---------------------------------------------\n");

    // Check Safe State
    if(count == n)
    {
        printf("\nSystem is in SAFE STATE.\n");

        printf("Safe Sequence: ");

        for(i = 0; i < n; i++)
        {
            printf("P%d", safeSequence[i]);

            if(i != n - 1)
            {
                printf(" -> ");
            }
        }

        printf("\n");
    }
    else
    {
        printf("\nSystem is in UNSAFE STATE.\n");
        printf("Deadlock may occur.\n");
    }

    return 0;
}   