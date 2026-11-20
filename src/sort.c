#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/sort.h"

/* =========================================================
   MERGE SORT
   Time Complexity: O(n log n)
   Extra Space: O(n)
   ========================================================= */

static void merge(Book books[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Book *L = malloc(n1 * sizeof(Book));
    Book *R = malloc(n2 * sizeof(Book));

    if (L == NULL || R == NULL)
    {
        printf("Memory allocation failed in Merge Sort.\n");
        free(L);
        free(R);
        return;
    }

    for (int i = 0; i < n1; i++)
        L[i] = books[left + i];

    for (int j = 0; j < n2; j++)
        R[j] = books[mid + 1 + j];

    int i = 0;
    int j = 0;
    int k = left;

    while (i < n1 && j < n2)
    {
        if (strcmp(L[i].title, R[j].title) <= 0)
        {
            books[k] = L[i];
            i++;
        }
        else
        {
            books[k] = R[j];
            j++;
        }

        k++;
    }

    while (i < n1)
    {
        books[k] = L[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        books[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

void mergeSort(Book books[], int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;

        mergeSort(books, left, mid);
        mergeSort(books, mid + 1, right);

        merge(books, left, mid, right);
    }
}


/* =========================================================
   QUICK SORT
   Average Time Complexity: O(n log n)
   Worst Case: O(n^2)
   ========================================================= */

static void swapBooks(Book *a, Book *b)
{
    Book temp = *a;
    *a = *b;
    *b = temp;
}

static int partition(Book books[], int low, int high)
{
    char pivot[100];

    strcpy(pivot, books[high].title);

    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (strcmp(books[j].title, pivot) <= 0)
        {
            i++;
            swapBooks(&books[i], &books[j]);
        }
    }

    swapBooks(&books[i + 1], &books[high]);

    return i + 1;
}

void quickSort(Book books[], int low, int high)
{
    if (low < high)
    {
        int pivotIndex = partition(books, low, high);

        quickSort(books, low, pivotIndex - 1);
        quickSort(books, pivotIndex + 1, high);
    }
}