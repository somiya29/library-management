#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/library.h"
#include "../include/search.h"
#include "../include/sort.h"
#include "../include/recommendation.h"
#include "../include/string_matching.h"

int main(void)
{
    /* Allocate memory for books */
    Book *books = malloc(MAX_BOOKS * sizeof(Book));

    if (books == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    /* Load books from CSV */
    int count = loadBooks("data/books.csv", books);

    if (count == 0)
    {
        printf("Could not load books.\n");
        free(books);
        return 1;
    }

    /* Create user */
    User user;
    initializeUser(&user, 1, "Student");

    int choice;
    int id;
    int index;
    char input[150];

    do
    {
        printf("\n===== DIGITAL LIBRARY =====\n");

        printf("\nLIBRARY\n");
        printf("1. View All Books\n");
        printf("2. Search by Title\n");
        printf("3. Search by Genre\n");
        printf("4. Search by Keyword\n");
        printf("5. Linear Search by ID\n");

        printf("\nSORTING\n");
        printf("6. Merge Sort\n");
        printf("7. Quick Sort\n");

        printf("\nBINARY SEARCH\n");
        printf("8. Iterative Binary Search\n");
        printf("9. Recursive Binary Search\n");

        printf("\nUSER & RECOMMENDATION\n");
        printf("10. Add Book to History\n");
        printf("11. View History\n");
        printf("12. Recommend Books\n");

        printf("\nSTRING MATCHING\n");
        printf("13. KMP Search\n");
        printf("14. Rabin-Karp Search\n");

        printf("\n0. Exit\n");
        printf("Enter choice: ");

        scanf("%d", &choice);
        getchar();

        switch (choice)
        {
            /* View all books */
            case 1:
                displayAllBooks(books, count);
                break;


            /* Search by title */
            case 2:
                printf("Enter title: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';

                searchByTitle(books, count, input);
                break;


            /* Search by genre */
            case 3:
                printf("Enter genre: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';

                searchByGenre(books, count, input);
                break;


            /* Search by keyword */
            case 4:
                printf("Enter keyword: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';

                searchByKeyword(books, count, input);
                break;


            /* Linear search */
            case 5:
                printf("Enter Book ID: ");
                scanf("%d", &id);
                getchar();

                searchById(books, count, id);
                break;


            /* Merge sort */
            case 6:
                mergeSort(books, 0, count - 1);

                printf("\nBooks sorted using Merge Sort.\n");
                displayAllBooks(books, count);
                break;


            /* Quick sort */
            case 7:
                quickSort(books, 0, count - 1);

                printf("\nBooks sorted using Quick Sort.\n");
                displayAllBooks(books, count);
                break;


            /* Iterative binary search */
            case 8:
                /* Reload original ID-ordered dataset */
                count = loadBooks("data/books.csv", books);

                printf("Enter Book ID: ");
                scanf("%d", &id);
                getchar();

                index = iterativeBinarySearch(books, count, id);

                if (index != -1)
                    displayBook(books[index]);
                else
                    printf("Book not found.\n");

                break;


            /* Recursive binary search */
            case 9:
                /* Reload original ID-ordered dataset */
                count = loadBooks("data/books.csv", books);

                printf("Enter Book ID: ");
                scanf("%d", &id);
                getchar();

                index = recursiveBinarySearch(
                    books,
                    0,
                    count - 1,
                    id
                );

                if (index != -1)
                    displayBook(books[index]);
                else
                    printf("Book not found.\n");

                break;


            /* Add to reading history */
            case 10:
                printf("Enter Book ID: ");
                scanf("%d", &id);
                getchar();

                addToHistory(&user, books, count, id);
                break;


            /* View reading history */
            case 11:
                displayHistory(&user, books, count);
                break;


            /* Personalized recommendations */
            case 12:
                recommendBooks(&user, books, count);
                break;


            /* KMP */
            case 13:
                printf("Enter pattern: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';

                searchBooksKMP(books, count, input);
                break;


            /* Rabin-Karp */
            case 14:
                printf("Enter pattern: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';

                searchBooksRabinKarp(books, count, input);
                break;


            /* Exit */
            case 0:
                printf("\nLibrary closed.\n");
                break;


            default:
                printf("\nInvalid choice.\n");
        }

    } while (choice != 0);

    /* Free allocated memory */
    free(books);

    return 0;
}