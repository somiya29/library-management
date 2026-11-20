#ifndef STRING_MATCHING_H
#define STRING_MATCHING_H

#include "library.h"

/* Returns 1 if pattern exists, otherwise 0 */
int kmpSearch(const char *text, const char *pattern);
int rabinKarpSearch(const char *text, const char *pattern);

/* Search library using each algorithm */
void searchBooksKMP(Book books[], int count, const char *pattern);
void searchBooksRabinKarp(Book books[], int count, const char *pattern);

#endif