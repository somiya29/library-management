#include <stdio.h>
#include <string.h>
#include "../include/recommendation.h"


/* ==========================================
   INITIALIZE USER
   ========================================== */

void initializeUser(User *user, int id, const char *name)
{
    user->userId = id;

    strcpy(user->name, name);

    user->historyCount = 0;
}


/* ==========================================
   CHECK WHETHER BOOK IS ALREADY READ
   ========================================== */

static int alreadyRead(User *user, int bookId)
{
    for (int i = 0; i < user->historyCount; i++)
    {
        if (user->history[i] == bookId)
        {
            return 1;
        }
    }

    return 0;
}


/* ==========================================
   ADD BOOK TO READING HISTORY
   ========================================== */

void addToHistory(
    User *user,
    Book books[],
    int count,
    int bookId
)
{
    int found = 0;

    for (int i = 0; i < count; i++)
    {
        if (books[i].id == bookId)
        {
            found = 1;

            if (alreadyRead(user, bookId))
            {
                printf("\nBook is already in your reading history.\n");
                return;
            }

            if (user->historyCount >= MAX_HISTORY)
            {
                printf("\nReading history is full.\n");
                return;
            }

            user->history[user->historyCount] = bookId;

            user->historyCount++;

            printf("\nBook added to reading history!\n");
            printf("Title: %s\n", books[i].title);
            printf("Genre: %s\n", books[i].genre);

            return;
        }
    }

    if (!found)
    {
        printf("\nBook ID %d does not exist.\n", bookId);
    }
}


/* ==========================================
   DISPLAY READING HISTORY
   ========================================== */

void displayHistory(
    User *user,
    Book books[],
    int count
)
{
    printf("\n========================================\n");
    printf("          READING HISTORY\n");
    printf("========================================\n");

    printf("User: %s\n", user->name);

    if (user->historyCount == 0)
    {
        printf("\nNo books have been read yet.\n");
        return;
    }

    for (int h = 0; h < user->historyCount; h++)
    {
        for (int i = 0; i < count; i++)
        {
            if (books[i].id == user->history[h])
            {
                printf(
                    "%d | %s | %s | %.1f\n",
                    books[i].id,
                    books[i].title,
                    books[i].genre,
                    books[i].rating
                );

                break;
            }
        }
    }
}


/* ==========================================
   FIND FAVORITE GENRE
   ========================================== */

void findFavoriteGenre(
    User *user,
    Book books[],
    int count,
    char favoriteGenre[]
)
{
    char genres[MAX_HISTORY][40];

    int genreCounts[MAX_HISTORY];

    int genreTotal = 0;

    for (int i = 0; i < MAX_HISTORY; i++)
    {
        genreCounts[i] = 0;
    }


    for (int h = 0; h < user->historyCount; h++)
    {
        for (int b = 0; b < count; b++)
        {
            if (books[b].id == user->history[h])
            {
                int foundGenre = -1;

                for (int g = 0; g < genreTotal; g++)
                {
                    if (strcmp(
                            genres[g],
                            books[b].genre
                        ) == 0)
                    {
                        foundGenre = g;
                        break;
                    }
                }


                if (foundGenre == -1)
                {
                    strcpy(
                        genres[genreTotal],
                        books[b].genre
                    );

                    genreCounts[genreTotal] = 1;

                    genreTotal++;
                }
                else
                {
                    genreCounts[foundGenre]++;
                }

                break;
            }
        }
    }


    if (genreTotal == 0)
    {
        favoriteGenre[0] = '\0';
        return;
    }


    int maxIndex = 0;

    for (int i = 1; i < genreTotal; i++)
    {
        if (genreCounts[i] > genreCounts[maxIndex])
        {
            maxIndex = i;
        }
    }


    strcpy(
        favoriteGenre,
        genres[maxIndex]
    );
}


/* ==========================================
   RECOMMENDATION ENGINE
   ========================================== */

void recommendBooks(
    User *user,
    Book books[],
    int count
)
{
    printf("\n========================================\n");
    printf("       PERSONALIZED RECOMMENDATIONS\n");
    printf("========================================\n");


    if (user->historyCount == 0)
    {
        printf("\nYour reading history is empty.\n");
        printf("Read some books first to get recommendations.\n");

        return;
    }


    char favoriteGenre[40];

    findFavoriteGenre(
        user,
        books,
        count,
        favoriteGenre
    );


    printf("\nFavorite Genre Detected: %s\n", favoriteGenre);

    printf(
        "Recommendation Strategy: Genre + Rating\n"
    );

    printf("----------------------------------------\n");


    /*
       Store possible recommendations.
    */

    Book recommendations[MAX_HISTORY];

    int recommendationCount = 0;


    for (int i = 0; i < count; i++)
    {
        if (
            strcmp(
                books[i].genre,
                favoriteGenre
            ) == 0
            &&
            !alreadyRead(user, books[i].id)
        )
        {
            recommendations[recommendationCount] =
                books[i];

            recommendationCount++;
        }
    }


    if (recommendationCount == 0)
    {
        printf(
            "\nNo unread books available in your favorite genre.\n"
        );

        return;
    }


    /*
       Sort recommendations by rating.

       Simple selection-based ranking is enough here
       because the recommendation candidate set is small.
    */

    for (int i = 0; i < recommendationCount - 1; i++)
    {
        int best = i;

        for (
            int j = i + 1;
            j < recommendationCount;
            j++
        )
        {
            if (
                recommendations[j].rating >
                recommendations[best].rating
            )
            {
                best = j;
            }
        }


        if (best != i)
        {
            Book temp = recommendations[i];

            recommendations[i] =
                recommendations[best];

            recommendations[best] = temp;
        }
    }


    printf("\nRecommended for %s:\n\n", user->name);


    int limit = recommendationCount;

    if (limit > 5)
    {
        limit = 5;
    }


    for (int i = 0; i < limit; i++)
    {
        printf(
            "%d. %s\n",
            i + 1,
            recommendations[i].title
        );

        printf(
            "   Author: %s\n",
            recommendations[i].author
        );

        printf(
            "   Genre: %s\n",
            recommendations[i].genre
        );

        printf(
            "   Rating: %.1f\n",
            recommendations[i].rating
        );

        printf(
            "   Reason: Matches your favorite genre.\n\n"
        );
    }
}