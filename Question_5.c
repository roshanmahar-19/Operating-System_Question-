#include<stdio.h>

int main(){

    int bt[20], rem_bt[20], wt[20], tat[20];
    int i, n, tq;
    int time = 0, remain;
    float avg_wt = 0, avg_tat = 0;

    printf("Enter Number of Processes: ");
    scanf("%d",&n);

    remain = n;

    for(i=0;i<n;i++)
    {
        printf("Enter Burst Time for Process P%d: ",i+1);
        scanf("%d",&bt[i]);
        rem_bt[i] = bt[i];
    }

    printf("Enter Time Quantum: ");
    scanf("%d",&tq);

    while(remain!=0)
    {
        for(i=0;i<n;i++)
        {
            if(rem_bt[i]>0)
            {
                if(rem_bt[i]<=tq)
                {
                    time += rem_bt[i];
                    tat[i] = time;
                    wt[i] = tat[i] - bt[i];
                    rem_bt[i]=0;
                    remain--;
                }
                else
                {
                    rem_bt[i]-=tq;
                    time += tq;
                }
            }
        }
    }

    printf("\n---------------------------------------------------------------");
    printf("\nProcess\tBurst Time\tWaiting Time\tTurnaround Time");
    printf("\n---------------------------------------------------------------");

    for(i=0;i<n;i++)
    {
        avg_wt += wt[i];
        avg_tat += tat[i];

        printf("\nP%d\t%d\t\t%d\t\t%d",
               i+1,bt[i],wt[i],tat[i]);
    }

    printf("\n---------------------------------------------------------------");

    printf("\nAverage Waiting Time = %.2f",avg_wt/n);

    printf("\nAverage Turnaround Time = %.2f",avg_tat/n);

    return 0;

}