#include <stdio.h>
#include <string.h>
#include "../include/library.h"

int loadBooks(const char *filename, Book books[])
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("ERROR: books.csv could not be opened!\n");
        return 0;
    }

    char line[500];
    int count = 0;

    /* Skip header */
    fgets(line, sizeof(line), file);

    while (count < MAX_BOOKS && fgets(line, sizeof(line), file) != NULL)
    {
        int parsed;

        if (strchr(line, '\t') != NULL)
        {
            parsed = sscanf(line,
                            "%d\t%99[^\t]\t%79[^\t]\t%39[^\t]\t%149[^\t]\t%f\t%d",
                            &books[count].id,
                            books[count].title,
                            books[count].author,
                            books[count].genre,
                            books[count].keywords,
                            &books[count].rating,
                            &books[count].available);
        }
        else
        {
            parsed = sscanf(line,
                            "%d,%99[^,],%79[^,],%39[^,],%149[^,],%f,%d",
                            &books[count].id,
                            books[count].title,
                            books[count].author,
                            books[count].genre,
                            books[count].keywords,
                            &books[count].rating,
                            &books[count].available);
        }

        if (parsed == 7)
        {
            count++;
        }
    }

    fclose(file);

    return count;
}

void displayBook(Book book)
{
    printf("%d | %s | %s | %s | %.1f\n",
           book.id,
           book.title,
           book.author,
           book.genre,
           book.rating);
}

void displayAllBooks(Book books[], int count)
{
    int i;

    for (i = 0; i < count; i++)
    {
        displayBook(books[i]);
    }
}