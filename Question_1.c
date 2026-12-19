// 1. C program to simulate producer-consumer using semaphores
#include <stdio.h>

int mutex = 1;
int full = 0;
int empty = 5;
int x = 0;



void producer()
{
    if (mutex == 1 && empty > 0)
    {
        mutex = 0;
        x++;
        full++;
        empty--;  

        printf("\nProducer produced item %d", x);

        mutex = 1;
    }
    else
    {
        printf("\nBuffer is full!");
    }
}



void consumer()
{
    if (mutex == 1 && full > 0)
    {
        mutex = 0;

        printf("\nConsumer consumed item %d", x);

        x--;
        full--;
        empty++;

        mutex = 1;
    }
    else
    {
        printf("\nBuffer is Empty!");
    }
}



int main()
{
    int choice;

    while (1)
    {
        printf("\n\nProducer Consumer Problem");
        printf("\n--------------------------");
        printf("\n1. Producer");
        printf("\n2. Consumer");
        printf("\n3. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            producer();
            break;

        case 2:
            consumer();
            break;

        case 3:
            return 0;

        default:
            printf("\nInvalid Choice");
        }

        printf("\nBuffer Status");
        printf("\nFull = %d", full);
        printf("\nEmpty = %d\n", empty);
    }
    return 0;
}
