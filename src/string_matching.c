#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "../include/string_matching.h"

#define PRIME 101
#define ALPHABET_SIZE 256

/* Convert text to lowercase for case-insensitive matching */
static void toLowerString(
    const char *source,
    char *destination,
    int maxSize
)
{
    int i = 0;

    while (source[i] != '\0' && i < maxSize - 1)
    {
        destination[i] =
            (char)tolower((unsigned char)source[i]);

        i++;
    }

    destination[i] = '\0';
}


/* =========================================================
   KMP STRING MATCHING
   Time Complexity: O(n + m)
   ========================================================= */

static void computeLPS(
    const char *pattern,
    int length,
    int lps[]
)
{
    int len = 0;
    int i = 1;

    lps[0] = 0;

    while (i < length)
    {
        if (pattern[i] == pattern[len])
        {
            len++;
            lps[i] = len;
            i++;
        }
        else
        {
            if (len != 0)
            {
                len = lps[len - 1];
            }
            else
            {
                lps[i] = 0;
                i++;
            }
        }
    }
}


int kmpSearch(const char *text, const char *pattern)
{
    char lowerText[500];
    char lowerPattern[200];

    toLowerString(text, lowerText, sizeof(lowerText));
    toLowerString(pattern, lowerPattern, sizeof(lowerPattern));

    int n = (int)strlen(lowerText);
    int m = (int)strlen(lowerPattern);

    if (m == 0)
        return 1;

    if (m > n)
        return 0;

    int lps[200];

    computeLPS(lowerPattern, m, lps);

    int i = 0;
    int j = 0;

    while (i < n)
    {
        if (lowerPattern[j] == lowerText[i])
        {
            i++;
            j++;
        }

        if (j == m)
        {
            return 1;
        }

        if (i < n &&
            lowerPattern[j] != lowerText[i])
        {
            if (j != 0)
            {
                j = lps[j - 1];
            }
            else
            {
                i++;
            }
        }
    }

    return 0;
}


/* =========================================================
   RABIN-KARP STRING MATCHING

   Average: O(n + m)
   Worst:   O(n * m)
   ========================================================= */

int rabinKarpSearch(
    const char *text,
    const char *pattern
)
{
    char lowerText[500];
    char lowerPattern[200];

    toLowerString(text, lowerText, sizeof(lowerText));
    toLowerString(pattern, lowerPattern, sizeof(lowerPattern));

    int n = (int)strlen(lowerText);
    int m = (int)strlen(lowerPattern);

    if (m == 0)
        return 1;

    if (m > n)
        return 0;

    int patternHash = 0;
    int textHash = 0;
    int h = 1;

    for (int i = 0; i < m - 1; i++)
    {
        h = (h * ALPHABET_SIZE) % PRIME;
    }

    for (int i = 0; i < m; i++)
    {
        patternHash =
            (ALPHABET_SIZE * patternHash +
             (unsigned char)lowerPattern[i]) % PRIME;

        textHash =
            (ALPHABET_SIZE * textHash +
             (unsigned char)lowerText[i]) % PRIME;
    }

    for (int i = 0; i <= n - m; i++)
    {
        if (patternHash == textHash)
        {
            int j;

            for (j = 0; j < m; j++)
            {
                if (lowerText[i + j] !=
                    lowerPattern[j])
                {
                    break;
                }
            }

            if (j == m)
            {
                return 1;
            }
        }

        if (i < n - m)
        {
            textHash =
                (ALPHABET_SIZE *
                 (textHash -
                  (unsigned char)lowerText[i] * h)
                 +
                 (unsigned char)lowerText[i + m])
                % PRIME;

            if (textHash < 0)
            {
                textHash += PRIME;
            }
        }
    }

    return 0;
}


/* =========================================================
   SEARCH BOOKS USING KMP
   ========================================================= */

void searchBooksKMP(
    Book books[],
    int count,
    const char *pattern
)
{
    int found = 0;

    printf("\n========================================\n");
    printf("             KMP SEARCH\n");
    printf("========================================\n");

    for (int i = 0; i < count; i++)
    {
        if (
            kmpSearch(books[i].title, pattern) ||
            kmpSearch(books[i].author, pattern) ||
            kmpSearch(books[i].keywords, pattern)
        )
        {
            displayBook(books[i]);
            found = 1;
        }
    }

    if (!found)
    {
        printf(
            "\nNo books matched pattern \"%s\".\n",
            pattern
        );
    }

    printf("\nAlgorithm: Knuth-Morris-Pratt (KMP)\n");
    printf("Time Complexity: O(n + m)\n");
}


/* =========================================================
   SEARCH BOOKS USING RABIN-KARP
   ========================================================= */

void searchBooksRabinKarp(
    Book books[],
    int count,
    const char *pattern
)
{
    int found = 0;

    printf("\n========================================\n");
    printf("          RABIN-KARP SEARCH\n");
    printf("========================================\n");

    for (int i = 0; i < count; i++)
    {
        if (
            rabinKarpSearch(books[i].title, pattern) ||
            rabinKarpSearch(books[i].author, pattern) ||
            rabinKarpSearch(books[i].keywords, pattern)
        )
        {
            displayBook(books[i]);
            found = 1;
        }
    }

    if (!found)
    {
        printf(
            "\nNo books matched pattern \"%s\".\n",
            pattern
        );
    }

    printf("\nAlgorithm: Rabin-Karp\n");
    printf("Average Time Complexity: O(n + m)\n");
    printf("Worst Case: O(n * m)\n");
}