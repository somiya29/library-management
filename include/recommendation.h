#ifndef RECOMMENDATION_H
#define RECOMMENDATION_H

#include "library.h"

#define MAX_HISTORY 100

typedef struct
{
    int userId;
    char name[100];

    int history[MAX_HISTORY];
    int historyCount;

} User;


/* Initialize user */
void initializeUser(User *user, int id, const char *name);


/* Add book to reading history */
void addToHistory(User *user, Book books[], int count, int bookId);


/* Display user's reading history */
void displayHistory(User *user, Book books[], int count);


/* Find user's favourite genre */
void findFavoriteGenre(
    User *user,
    Book books[],
    int count,
    char favoriteGenre[]
);


/* Generate recommendations */
void recommendBooks(
    User *user,
    Book books[],
    int count
);

#endif