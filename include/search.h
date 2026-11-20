#ifndef SEARCH_H
#define SEARCH_H

#include "library.h"

/* Linear-search based functions */
void searchByTitle(Book books[], int count, const char *title);
void searchByGenre(Book books[], int count, const char *genre);
void searchByKeyword(Book books[], int count, const char *keyword);
void searchById(Book books[], int count, int id);
int iterativeBinarySearch(Book books[], int count, int id);
int recursiveBinarySearch(Book books[], int left, int right, int id);
#endif