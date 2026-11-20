#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../include/benchmark.h"
#include "../include/sort.h"
#include "../include/search.h"
#include "../include/string_matching.h"


/* =========================================================
   COPY BOOK ARRAY
   ========================================================= */

static void copyBooks(
    Book destination[],
    Book source[],
    int count
)
{
    for (int i = 0; i < count; i++)
    {
        destination[i] = source[i];
    }
}


/* =========================================================
   ALGORITHM BENCHMARK
   MERGE SORT VS QUICK SORT
   ========================================================= */

void runAlgorithmBenchmark(
    Book books[],
    int count
)
{
    Book *mergeBooks;
    Book *quickBooks;

    clock_t start;
    clock_t end;

    double mergeTime;
    double quickTime;

    mergeBooks = malloc(count * sizeof(Book));
    quickBooks = malloc(count * sizeof(Book));

    if (mergeBooks == NULL || quickBooks == NULL)
    {
        printf("\nMemory allocation failed.\n");

        free(mergeBooks);
        free(quickBooks);

        return;
    }

    copyBooks(
        mergeBooks,
        books,
        count
    );

    copyBooks(
        quickBooks,
        books,
        count
    );


    /* MERGE SORT BENCHMARK */

    start = clock();

    mergeSort(
        mergeBooks,
        0,
        count - 1
    );

    end = clock();

    mergeTime =
        ((double)(end - start) /
         CLOCKS_PER_SEC) * 1000.0;


    /* QUICK SORT BENCHMARK */

    start = clock();

    quickSort(
        quickBooks,
        0,
        count - 1
    );

    end = clock();

    quickTime =
        ((double)(end - start) /
         CLOCKS_PER_SEC) * 1000.0;


    printf("\n");
    printf("============================================\n");
    printf("          ALGORITHM BENCHMARK\n");
    printf("============================================\n");

    printf("Dataset Size: %d books\n\n", count);

    printf("--------------------------------------------\n");
    printf("MERGE SORT\n");
    printf("--------------------------------------------\n");

    printf(
        "Execution Time : %.6f ms\n",
        mergeTime
    );

    printf(
        "Time Complexity: O(n log n)\n"
    );

    printf(
        "Extra Memory   : O(n)\n"
    );


    printf("\n--------------------------------------------\n");
    printf("QUICK SORT\n");
    printf("--------------------------------------------\n");

    printf(
        "Execution Time : %.6f ms\n",
        quickTime
    );

    printf(
        "Average        : O(n log n)\n"
    );

    printf(
        "Worst Case     : O(n^2)\n"
    );

    printf(
        "Extra Memory   : recursion stack\n"
    );


    printf("\n--------------------------------------------\n");

    if (mergeTime < quickTime)
    {
        printf(
            "Measured Result: Merge Sort was faster.\n"
        );
    }
    else if (quickTime < mergeTime)
    {
        printf(
            "Measured Result: Quick Sort was faster.\n"
        );
    }
    else
    {
        printf(
            "Measured Result: Same measured time.\n"
        );
    }

    printf("--------------------------------------------\n");

    free(mergeBooks);
    free(quickBooks);
}


/* =========================================================
   NORMAL OPERATION SCENARIO
   ========================================================= */

void runNormalScenario(
    Book books[],
    int count
)
{
    printf("\n");
    printf("============================================\n");
    printf("       SCENARIO 1: NORMAL OPERATION\n");
    printf("============================================\n");

    printf(
        "Objective: Demonstrate normal library search.\n\n"
    );

    printf("Searching for genre: Technology\n");

    searchByGenre(
        books,
        count,
        "Technology"
    );

    printf("\nSearching for keyword: programming\n");

    searchByKeyword(
        books,
        count,
        "programming"
    );

    printf("\n--------------------------------------------\n");
    printf("Scenario Status: SUCCESS\n");
    printf("Library search is operating normally.\n");
    printf("--------------------------------------------\n");
}


/* =========================================================
   CAPACITY / CONSTRAINT SHOCK
   ========================================================= */

void runCapacityShockScenario(
    Book books[],
    int count
)
{
    printf("\n");
    printf("============================================\n");
    printf("    SCENARIO 2: CAPACITY / CONSTRAINT SHOCK\n");
    printf("============================================\n");

    printf(
        "Constraint: Only 3 books can be selected.\n"
    );

    printf(
        "Selection rule: Highest-rated available books.\n\n"
    );


    Book bestBooks[3];

    int selected = 0;


    for (int i = 0; i < count; i++)
    {
        if (!books[i].available)
        {
            continue;
        }


        if (selected < 3)
        {
            bestBooks[selected] = books[i];

            selected++;
        }
        else
        {
            int lowest = 0;

            for (int j = 1; j < 3; j++)
            {
                if (
                    bestBooks[j].rating <
                    bestBooks[lowest].rating
                )
                {
                    lowest = j;
                }
            }


            if (
                books[i].rating >
                bestBooks[lowest].rating
            )
            {
                bestBooks[lowest] = books[i];
            }
        }
    }


    /* Sort selected books by rating */

    for (int i = 0; i < selected - 1; i++)
    {
        for (int j = i + 1; j < selected; j++)
        {
            if (
                bestBooks[j].rating >
                bestBooks[i].rating
            )
            {
                Book temp = bestBooks[i];

                bestBooks[i] = bestBooks[j];

                bestBooks[j] = temp;
            }
        }
    }


    printf(
        "System response under capacity restriction:\n\n"
    );


    for (int i = 0; i < selected; i++)
    {
        printf(
            "%d. %s\n",
            i + 1,
            bestBooks[i].title
        );

        printf(
            "   Genre : %s\n",
            bestBooks[i].genre
        );

        printf(
            "   Rating: %.1f\n\n",
            bestBooks[i].rating
        );
    }


    printf("--------------------------------------------\n");
    printf("Capacity Limit: 3 books\n");
    printf("Strategy: Rating-based prioritization\n");
    printf("Scenario Status: CONSTRAINT HANDLED\n");
    printf("--------------------------------------------\n");
}


/* =========================================================
   LARGE DATA STRESS TEST
   ========================================================= */

void runStressTest(void)
{
    const int sizes[] =
    {
        1000,
        5000,
        10000
    };

    const int numberOfTests = 3;


    printf("\n");
    printf("============================================\n");
    printf("       SCENARIO 3: LARGE DATA STRESS TEST\n");
    printf("============================================\n");

    printf(
        "Synthetic datasets are generated in memory.\n"
    );

    printf(
        "Algorithms: Merge Sort vs Quick Sort\n\n"
    );


    for (int test = 0; test < numberOfTests; test++)
    {
        int size = sizes[test];


        Book *mergeData =
            malloc(size * sizeof(Book));

        Book *quickData =
            malloc(size * sizeof(Book));


        if (
            mergeData == NULL ||
            quickData == NULL
        )
        {
            printf(
                "Memory allocation failed for %d records.\n",
                size
            );

            free(mergeData);
            free(quickData);

            continue;
        }


        /*
         * Generate synthetic books.
         *
         * Reverse ordering provides a useful
         * sorting workload.
         */

        for (int i = 0; i < size; i++)
        {
            int value = size - i;

            mergeData[i].id = value;

            snprintf(
                mergeData[i].title,
                sizeof(mergeData[i].title),
                "Synthetic Book %06d",
                value
            );

            strcpy(
                mergeData[i].author,
                "Stress Test Author"
            );

            strcpy(
                mergeData[i].genre,
                "Synthetic"
            );

            strcpy(
                mergeData[i].keywords,
                "benchmark stress test"
            );

            mergeData[i].rating =
                3.0f + (value % 20) / 10.0f;

            mergeData[i].available = 1;


            quickData[i] = mergeData[i];
        }


        clock_t start;
        clock_t end;

        double mergeTime;
        double quickTime;


        /* MERGE SORT */

        start = clock();

        mergeSort(
            mergeData,
            0,
            size - 1
        );

        end = clock();

        mergeTime =
            ((double)(end - start) /
             CLOCKS_PER_SEC) * 1000.0;


        /* QUICK SORT */

        start = clock();

        quickSort(
            quickData,
            0,
            size - 1
        );

        end = clock();

        quickTime =
            ((double)(end - start) /
             CLOCKS_PER_SEC) * 1000.0;


        printf("--------------------------------------------\n");

        printf(
            "DATASET SIZE: %d records\n",
            size
        );

        printf(
            "Merge Sort: %.6f ms\n",
            mergeTime
        );

        printf(
            "Quick Sort: %.6f ms\n",
            quickTime
        );


        if (mergeTime < quickTime)
        {
            printf(
                "Measured Winner: Merge Sort\n"
            );
        }
        else if (quickTime < mergeTime)
        {
            printf(
                "Measured Winner: Quick Sort\n"
            );
        }
        else
        {
            printf(
                "Measured Result: Tie\n"
            );
        }


        free(mergeData);
        free(quickData);
    }


    printf("--------------------------------------------\n");

    printf(
        "Stress Test Status: COMPLETED\n"
    );

    printf(
        "Memory Strategy: Dynamic heap allocation\n"
    );

    printf(
        "Maximum Test Size: 10000 records\n"
    );

    printf("============================================\n");
}