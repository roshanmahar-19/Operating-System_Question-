//C program to simulate FIFO page replacement algorithm. 
#include <stdio.h>

int main()
{
    int pages[50], frames[10];
    int n, f, i, j;
    int pageFaults = 0, pageHits = 0;
    int pointer = 0;
    int found;

    // Input number of frames
    printf("Enter number of page frames: ");
    scanf("%d", &f);

    // Input number of pages
    printf("Enter number of pages: ");
    scanf("%d", &n);

    // Input page reference string
    printf("Enter the page reference string:\n");

    for (i = 0; i < n; i++)
    {
        scanf("%d", &pages[i]);
    }

    // Initialize frames with -1
    for (i = 0; i < f; i++)
    {
        frames[i] = -1;
    }

    printf("\n---------------------------------\n");
    printf("FIFO Page Replacement Algorithm\n");
    printf("---------------------------------\n");

    // Process each page
    for (i = 0; i < n; i++)
    {
        found = 0;

        // Check whether page is already present
        for (j = 0; j < f; j++)
        {
            if (frames[j] == pages[i])
            {
                found = 1;
                pageHits++;
                break;
            }
        }

        // If page is not found
        if (found == 0)
        {
            frames[pointer] = pages[i];

            // Move pointer circularly
            pointer = (pointer + 1) % f;

            pageFaults++;
        }

        // Display current frame contents
        printf("\nPage %d: ", pages[i]); 

        for (j = 0; j < f; j++)
        {
            if (frames[j] == -1)
            {
                printf("- ");
            }
            else
            {
                printf("%d ", frames[j]);
            }
        }

        if (found == 1)
        {
            printf("Page Hit");
        }
        else
        {
            printf("Page Fault");
        }
    }

    // Display final result
    printf("\n---------------------------------\n");
    printf("Total Page Faults = %d\n", pageFaults);
    printf("Total Page Hits = %d\n", pageHits);
    printf("---------------------------------\n");

    return 0;
}