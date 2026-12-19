#include <stdio.h>

int main()
{
    int bt[20], wt[20], tat[20], p[20], pr[20];
    int i, j, n, temp;
    float avg_wt = 0, avg_tat = 0;

    printf("Enter Number of Processes: ");
    scanf("%d", &n);

    // Input Burst Time and Priority
    for (i = 0; i < n; i++)
    {
        printf("\nEnter Burst Time for Process P%d: ", i + 1);
        scanf("%d", &bt[i]);

        printf("Enter Priority for Process P%d: ", i + 1);
        scanf("%d", &pr[i]);

        p[i] = i + 1;
    }

    // Sort according to Priority
    for (i = 0; i < n - 1; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (pr[i] > pr[j])
            {
                temp = pr[i];
                pr[i] = pr[j];
                pr[j] = temp;

                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;

                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }
    //wait timing
    wt[0] = 0;

    for (i = 1; i < n; i++)
    {
        wt[i] = wt[i - 1] + bt[i - 1];
    }

    // Turnaround Time
    for (i = 0; i < n; i++)
    {
        tat[i] = wt[i] + bt[i];
        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    printf("\n---------------------------------------------------------------\n");
    printf("Process\tPriority\tBurst Time\tWaiting Time\tTurnaround Time\n");
    printf("---------------------------------------------------------------\n");

    for (i = 0; i < n; i++)
    {
        printf("P%d\t%d\t\t%d\t\t%d\t\t%d\n",
               p[i], pr[i], bt[i], wt[i], tat[i]);
    }

    printf("---------------------------------------------------------------\n");

    printf("Average Waiting Time = %.2f\n", avg_wt / n);
    printf("Average Turnaround Time = %.2f\n", avg_tat / n);

    return 0;
}
