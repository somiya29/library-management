#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "../include/search.h"

/* Case-insensitive substring search */
static int containsIgnoreCase(const char *text, const char *query)
{
    char lowerText[300];
    char lowerQuery[150];

    int i;

    for (i = 0; text[i] != '\0' && i < 299; i++)
    {
        lowerText[i] = (char)tolower((unsigned char)text[i]);
    }
    lowerText[i] = '\0';

    for (i = 0; query[i] != '\0' && i < 149; i++)
    {
        lowerQuery[i] = (char)tolower((unsigned char)query[i]);
    }
    lowerQuery[i] = '\0';

    return strstr(lowerText, lowerQuery) != NULL;
}


void searchByTitle(Book books[], int count, const char *title)
{
    int found = 0;

    printf("\n========== TITLE SEARCH ==========\n");

    for (int i = 0; i < count; i++)
    {
        if (containsIgnoreCase(books[i].title, title))
        {
            displayBook(books[i]);
            found = 1;
        }
    }

    if (!found)
    {
        printf("No book found with title containing \"%s\".\n", title);
    }
}


void searchByGenre(Book books[], int count, const char *genre)
{
    int found = 0;

    printf("\n========== GENRE SEARCH ==========\n");

    for (int i = 0; i < count; i++)
    {
        if (containsIgnoreCase(books[i].genre, genre))
        {
            displayBook(books[i]);
            found = 1;
        }
    }

    if (!found)
    {
        printf("No books found in genre \"%s\".\n", genre);
    }
}


void searchByKeyword(Book books[], int count, const char *keyword)
{
    int found = 0;

    printf("\n========== KEYWORD SEARCH ==========\n");

    for (int i = 0; i < count; i++)
    {
        if (containsIgnoreCase(books[i].keywords, keyword) ||
            containsIgnoreCase(books[i].title, keyword) ||
            containsIgnoreCase(books[i].author, keyword))
        {
            displayBook(books[i]);
            found = 1;
        }
    }

    if (!found)
    {
        printf("No books found for keyword \"%s\".\n", keyword);
    }
}


void searchById(Book books[], int count, int id)
{
    printf("\n========== ID SEARCH ==========\n");

    for (int i = 0; i < count; i++)
    {
        if (books[i].id == id)
        {
            displayBook(books[i]);
            return;
        }
    }

    printf("No book found with ID %d.\n", id);
}
/* =========================================================
   ITERATIVE BINARY SEARCH

   Requirement:
   Books must be sorted by ID.

   Time Complexity: O(log n)
   Space Complexity: O(1)
   ========================================================= */

int iterativeBinarySearch(Book books[], int count, int id)
{
    int left = 0;
    int right = count - 1;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;

        if (books[mid].id == id)
        {
            return mid;
        }

        if (books[mid].id < id)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }

    return -1;
}


/* =========================================================
   RECURSIVE BINARY SEARCH

   Time Complexity: O(log n)
   Space Complexity: O(log n) due to recursion
   ========================================================= */

int recursiveBinarySearch(Book books[], int left, int right, int id)
{
    if (left > right)
    {
        return -1;
    }

    int mid = left + (right - left) / 2;

    if (books[mid].id == id)
    {
        return mid;
    }

    if (books[mid].id < id)
    {
        return recursiveBinarySearch(
            books,
            mid + 1,
            right,
            id
        );
    }

    return recursiveBinarySearch(
        books,
        left,
        mid - 1,
        id
    );
}