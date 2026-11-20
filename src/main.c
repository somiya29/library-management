#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../include/library.h"
#include "../include/search.h"
#include "../include/sort.h"
#include "../include/recommendation.h"
#include "../include/string_matching.h"
#include "../include/graph.h"
#include "../include/benchmark.h"

int main(void)
{
    Book *books = malloc(MAX_BOOKS * sizeof(Book));

    if (books == NULL)
    {
        printf("ERROR: Memory allocation failed.\n");
        return 1;
    }

    int count = loadBooks("data/books.csv", books);

    if (count == 0)
    {
        printf("ERROR: Could not load books from data/books.csv\n");
        free(books);
        return 1;
    }

    int choice = -1;
    int id;
    char input[150];

    User currentUser;
    initializeUser(&currentUser, 1, "Student");

    do
    {
        printf("\n");
        printf("========================================================\n");
        printf("     DIGITAL LIBRARY SEARCH & RECOMMENDATION ENGINE\n");
        printf("========================================================\n");
        printf("Books in Library: %d\n", count);
        printf("Current User: %s\n", currentUser.name);

        printf("--------------------------------------------------------\n");
        printf("LIBRARY OPERATIONS\n");
        printf("1.  View All Books\n");
        printf("2.  Search Book by Title\n");
        printf("3.  Search Books by Genre\n");
        printf("4.  Search Books by Keyword\n");
        printf("5.  Search Book by ID - Linear Search\n");

        printf("--------------------------------------------------------\n");
        printf("SORTING & BINARY SEARCH\n");
        printf("6.  Sort Books - Merge Sort\n");
        printf("7.  Sort Books - Quick Sort\n");
        printf("8.  Iterative Binary Search by ID\n");
        printf("9.  Recursive Binary Search by ID\n");

        printf("--------------------------------------------------------\n");
        printf("USER & RECOMMENDATION\n");
        printf("10. Add Book to Reading History\n");
        printf("11. View Reading History\n");
        printf("12. Get Personalized Recommendations\n");

        printf("--------------------------------------------------------\n");
        printf("STRING MATCHING ALGORITHMS\n");
        printf("13. Pattern Search - KMP\n");
        printf("14. Pattern Search - Rabin-Karp\n");
        printf("15. Compare KMP vs Rabin-Karp\n");

        printf("--------------------------------------------------------\n");
        printf("GRAPH ALGORITHM\n");
        printf("16. Graph-Based Recommendation - Dijkstra\n");

        printf("--------------------------------------------------------\n");
        printf("BENCHMARK & DEMONSTRATION\n");
        printf("17. Algorithm Benchmark - Merge Sort vs Quick Sort\n");
        printf("18. Normal Operation Scenario\n");
        printf("19. Capacity / Constraint Shock Scenario\n");
        printf("20. Large-Data Stress Test\n");

        printf("--------------------------------------------------------\n");
        printf("0.  Exit\n");
        printf("========================================================\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input. Please enter a number.\n");

            while (getchar() != '\n')
            {
            }

            continue;
        }

        getchar();

        switch (choice)
        {
            /* =================================================
               VIEW ALL BOOKS
               ================================================= */

            case 1:
            {
                count = loadBooks("data/books.csv", books);

                printf("\n========== ALL BOOKS ==========\n");

                displayAllBooks(books, count);

                break;
            }


            /* =================================================
               TITLE SEARCH
               ================================================= */

            case 2:
            {
                count = loadBooks("data/books.csv", books);

                printf("\n========== TITLE SEARCH ==========\n");
                printf("Enter book title: ");

                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';

                searchByTitle(
                    books,
                    count,
                    input
                );

                break;
            }


            /* =================================================
               GENRE SEARCH
               ================================================= */

            case 3:
            {
                count = loadBooks("data/books.csv", books);

                printf("\n========== GENRE SEARCH ==========\n");
                printf("Enter genre: ");

                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';

                searchByGenre(
                    books,
                    count,
                    input
                );

                break;
            }


            /* =================================================
               KEYWORD SEARCH
               ================================================= */

            case 4:
            {
                count = loadBooks("data/books.csv", books);

                printf("\n========== KEYWORD SEARCH ==========\n");
                printf("Enter keyword: ");

                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';

                searchByKeyword(
                    books,
                    count,
                    input
                );

                break;
            }


            /* =================================================
               LINEAR SEARCH
               ================================================= */

            case 5:
            {
                count = loadBooks("data/books.csv", books);

                printf("\n========== LINEAR SEARCH ==========\n");
                printf("Enter Book ID: ");

                if (scanf("%d", &id) != 1)
                {
                    printf("Invalid Book ID.\n");

                    while (getchar() != '\n')
                    {
                    }

                    break;
                }

                getchar();

                searchById(
                    books,
                    count,
                    id
                );

                break;
            }


            /* =================================================
               MERGE SORT
               ================================================= */

            case 6:
            {
                count = loadBooks("data/books.csv", books);

                printf("\n========== MERGE SORT ==========\n");
                printf("Running Merge Sort...\n");

                mergeSort(
                    books,
                    0,
                    count - 1
                );

                printf("\nBooks sorted alphabetically.\n");
                printf("Algorithm: Merge Sort\n");
                printf("Time Complexity: O(n log n)\n");
                printf("Extra Space: O(n)\n\n");

                displayAllBooks(
                    books,
                    count
                );

                break;
            }


            /* =================================================
               QUICK SORT
               ================================================= */

            case 7:
            {
                count = loadBooks("data/books.csv", books);

                printf("\n========== QUICK SORT ==========\n");
                printf("Running Quick Sort...\n");

                quickSort(
                    books,
                    0,
                    count - 1
                );

                printf("\nBooks sorted alphabetically.\n");
                printf("Algorithm: Quick Sort\n");
                printf("Average Complexity: O(n log n)\n");
                printf("Worst Complexity: O(n^2)\n\n");

                displayAllBooks(
                    books,
                    count
                );

                break;
            }


            /* =================================================
               ITERATIVE BINARY SEARCH
               ================================================= */

            case 8:
            {
                int index;

                count = loadBooks("data/books.csv", books);

                printf("\n========================================\n");
                printf("       ITERATIVE BINARY SEARCH\n");
                printf("========================================\n");

                printf("Enter Book ID: ");

                if (scanf("%d", &id) != 1)
                {
                    printf("Invalid Book ID.\n");

                    while (getchar() != '\n')
                    {
                    }

                    break;
                }

                getchar();

                index = iterativeBinarySearch(
                    books,
                    count,
                    id
                );

                if (index != -1)
                {
                    printf("\nBook found successfully!\n");
                    printf("Algorithm: Iterative Binary Search\n");
                    printf("Time Complexity: O(log n)\n");
                    printf("Space Complexity: O(1)\n");

                    displayBook(books[index]);
                }
                else
                {
                    printf("\nBook not found.\n");
                }

                break;
            }


            /* =================================================
               RECURSIVE BINARY SEARCH
               ================================================= */

            case 9:
            {
                int index;

                count = loadBooks("data/books.csv", books);

                printf("\n========================================\n");
                printf("       RECURSIVE BINARY SEARCH\n");
                printf("========================================\n");

                printf("Enter Book ID: ");

                if (scanf("%d", &id) != 1)
                {
                    printf("Invalid Book ID.\n");

                    while (getchar() != '\n')
                    {
                    }

                    break;
                }

                getchar();

                index = recursiveBinarySearch(
                    books,
                    0,
                    count - 1,
                    id
                );

                if (index != -1)
                {
                    printf("\nBook found successfully!\n");
                    printf("Algorithm: Recursive Binary Search\n");
                    printf("Time Complexity: O(log n)\n");
                    printf("Space Complexity: O(log n)\n");

                    displayBook(books[index]);
                }
                else
                {
                    printf("\nBook not found.\n");
                }

                break;
            }


            /* =================================================
               ADD TO READING HISTORY
               ================================================= */

            case 10:
            {
                count = loadBooks("data/books.csv", books);

                printf("\n========================================\n");
                printf("        ADD TO READING HISTORY\n");
                printf("========================================\n");

                printf("Enter Book ID you have read: ");

                if (scanf("%d", &id) != 1)
                {
                    printf("Invalid Book ID.\n");

                    while (getchar() != '\n')
                    {
                    }

                    break;
                }

                getchar();

                addToHistory(
                    &currentUser,
                    books,
                    count,
                    id
                );

                break;
            }


            /* =================================================
               VIEW READING HISTORY
               ================================================= */

            case 11:
            {
                count = loadBooks("data/books.csv", books);

                displayHistory(
                    &currentUser,
                    books,
                    count
                );

                break;
            }


            /* =================================================
               PERSONALIZED RECOMMENDATIONS
               ================================================= */

            case 12:
            {
                count = loadBooks("data/books.csv", books);

                recommendBooks(
                    &currentUser,
                    books,
                    count
                );

                break;
            }


            /* =================================================
               KMP SEARCH
               ================================================= */

            case 13:
            {
                count = loadBooks("data/books.csv", books);

                printf("\n========================================\n");
                printf("          KMP PATTERN SEARCH\n");
                printf("========================================\n");

                printf("Enter word/pattern to search: ");

                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';

                searchBooksKMP(
                    books,
                    count,
                    input
                );

                break;
            }


            /* =================================================
               RABIN-KARP SEARCH
               ================================================= */

            case 14:
            {
                count = loadBooks("data/books.csv", books);

                printf("\n========================================\n");
                printf("       RABIN-KARP PATTERN SEARCH\n");
                printf("========================================\n");

                printf("Enter word/pattern to search: ");

                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';

                searchBooksRabinKarp(
                    books,
                    count,
                    input
                );

                break;
            }


            /* =================================================
               KMP VS RABIN-KARP
               ================================================= */

            case 15:
            {
                clock_t start;
                clock_t end;

                double kmpTime;
                double rabinTime;

                int kmpMatches = 0;
                int rabinMatches = 0;

                count = loadBooks("data/books.csv", books);

                printf("\n========================================\n");
                printf("      KMP VS RABIN-KARP COMPARISON\n");
                printf("========================================\n");

                printf("Enter pattern to benchmark: ");

                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';


                /* KMP benchmark */

                start = clock();

                for (int i = 0; i < count; i++)
                {
                    if (
                        kmpSearch(books[i].title, input) ||
                        kmpSearch(books[i].author, input) ||
                        kmpSearch(books[i].keywords, input)
                    )
                    {
                        kmpMatches++;
                    }
                }

                end = clock();

                kmpTime =
                    ((double)(end - start) /
                     CLOCKS_PER_SEC) * 1000.0;


                /* Rabin-Karp benchmark */

                start = clock();

                for (int i = 0; i < count; i++)
                {
                    if (
                        rabinKarpSearch(books[i].title, input) ||
                        rabinKarpSearch(books[i].author, input) ||
                        rabinKarpSearch(books[i].keywords, input)
                    )
                    {
                        rabinMatches++;
                    }
                }

                end = clock();

                rabinTime =
                    ((double)(end - start) /
                     CLOCKS_PER_SEC) * 1000.0;


                printf("\n----------------------------------------\n");
                printf("ALGORITHM COMPARISON RESULTS\n");
                printf("----------------------------------------\n");

                printf("Pattern: %s\n", input);
                printf("Dataset Size: %d books\n\n", count);

                printf("KMP\n");
                printf("Matches: %d\n", kmpMatches);
                printf("Execution Time: %.6f ms\n", kmpTime);
                printf("Complexity: O(n + m)\n\n");

                printf("RABIN-KARP\n");
                printf("Matches: %d\n", rabinMatches);
                printf("Execution Time: %.6f ms\n", rabinTime);
                printf("Average Complexity: O(n + m)\n");
                printf("Worst Complexity: O(n * m)\n");

                printf("----------------------------------------\n");

                if (kmpTime < rabinTime)
                {
                    printf("Result: KMP was faster for this test.\n");
                }
                else if (rabinTime < kmpTime)
                {
                    printf("Result: Rabin-Karp was faster for this test.\n");
                }
                else
                {
                    printf("Result: Same measured execution time.\n");
                }

                break;
            }


            /* =================================================
               DIJKSTRA GRAPH RECOMMENDATION
               ================================================= */

            case 16:
            {
                count = loadBooks("data/books.csv", books);

                printf("\n========================================\n");
                printf("   GRAPH-BASED BOOK RECOMMENDATION\n");
                printf("========================================\n");

                printf("\nAvailable demonstration books:\n\n");

                printf("1  - The Great Gatsby\n");
                printf("2  - Pride and Prejudice\n");
                printf("5  - Dune\n");
                printf("6  - The Hobbit\n");
                printf("19 - Foundation\n");
                printf("21 - Harry Potter and the Sorcerers Stone\n");

                printf("\nEnter starting Book ID: ");

                if (scanf("%d", &id) != 1)
                {
                    printf("Invalid Book ID.\n");

                    while (getchar() != '\n')
                    {
                    }

                    break;
                }

                getchar();

                dijkstraRecommendation(
                    books,
                    count,
                    id
                );

                break;
            }


            /* =================================================
               MERGE SORT VS QUICK SORT BENCHMARK
               ================================================= */

            case 17:
            {
                count = loadBooks("data/books.csv", books);

                runAlgorithmBenchmark(
                    books,
                    count
                );

                break;
            }


            /* =================================================
               NORMAL OPERATION SCENARIO
               ================================================= */

            case 18:
            {
                count = loadBooks("data/books.csv", books);

                runNormalScenario(
                    books,
                    count
                );

                break;
            }


            /* =================================================
               CAPACITY / CONSTRAINT SHOCK
               ================================================= */

            case 19:
            {
                count = loadBooks("data/books.csv", books);

                runCapacityShockScenario(
                    books,
                    count
                );

                break;
            }


            /* =================================================
               LARGE DATA STRESS TEST
               ================================================= */

            case 20:
            {
                printf("\n========================================\n");
                printf("        LARGE DATA STRESS TEST\n");
                printf("========================================\n");

                printf(
                    "Synthetic datasets up to 10,000 records "
                    "will be generated.\n"
                );

                printf(
                    "Merge Sort and Quick Sort will be compared.\n\n"
                );

                runStressTest();

                break;
            }


            /* =================================================
               EXIT
               ================================================= */

            case 0:
            {
                printf("\n========================================\n");
                printf("       DIGITAL LIBRARY CLOSED\n");
                printf("========================================\n");

                printf("Thank you for using the system!\n");

                break;
            }


            /* =================================================
               INVALID OPTION
               ================================================= */

            default:
            {
                printf(
                    "\nInvalid menu option. Please try again.\n"
                );

                break;
            }
        }

    } while (choice != 0);


    free(books);

    return 0;
}