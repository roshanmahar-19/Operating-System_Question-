// C program to simulate LRU page replacement algorithm. 
#include <stdio.h>

int main()
{
    int pages[50], frames[10], recent[10];
    int n, f;
    int i, j, k;

    int pageFaults = 0, pageHits = 0;
    int found, emptyFrame;
    int leastRecent, min;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter page reference string:\n");

    for (i = 0; i < n; i++)
    {
        scanf("%d", &pages[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d", &f);

    // Initialize frames as empty
    for (i = 0; i < f; i++)
    {
        frames[i] = -1;
        recent[i] = -1;
    }

    printf("\nPage\tFrames\n");
    printf("---------------------------------\n");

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

                // Update recent usage
                recent[j] = i;

                break;
            }
        }

        // Page Fault
        if (found == 0)
        {
            pageFaults++;
            emptyFrame = -1;

            // Check for empty frame
            for (j = 0; j < f; j++)
            {
                if (frames[j] == -1)
                {
                    emptyFrame = j;
                    break;
                }
            }

            // If empty frame is available
            if (emptyFrame != -1)
            {
                frames[emptyFrame] = pages[i];
                recent[emptyFrame] = i;
            }
            else
            {
                // Find Least Recently Used page
                min = recent[0];
                leastRecent = 0;

                for (j = 1; j < f; j++)
                {
                    if (recent[j] < min)
                    {
                        min = recent[j];
                        leastRecent = j;
                    }
                }

                // Replace LRU page
                frames[leastRecent] = pages[i];
                recent[leastRecent] = i;
            }
        }

        // Display frames

        printf("%d\t", pages[i]);

        for (k = 0; k < f; k++)
        {
            if (frames[k] == -1)
            {
                printf("- ");
            }
            else
            {
                printf("%d ", frames[k]);
            }
        }

        if (found == 1)
        {
            printf("Hit");
        }
        else
        {
            printf("Fault");
        }

        printf("\n");
    }

    printf("---------------------------------\n");

    printf("Total Page Hits = %d\n", pageHits);

    printf("Total Page Faults = %d\n", pageFaults);

    return 0;
}