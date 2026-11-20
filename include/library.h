#ifndef LIBRARY_H
#define LIBRARY_H

#define MAX_BOOKS 10000

typedef struct {
    int id;
    char title[100];
    char author[80];
    char genre[40];
    char keywords[150];
    float rating;
    int available;
} Book;

int loadBooks(const char *filename, Book books[]);
void displayBook(Book book);
void displayAllBooks(Book books[], int count);

#endif