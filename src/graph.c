#include <stdio.h>
#include "../include/graph.h"

#define INF 999999

static int findMinimumDistance(
    int distance[],
    int visited[],
    int size
)
{
    int minimum = INF;
    int minimumIndex = -1;

    for (int i = 0; i < size; i++)
    {
        if (!visited[i] && distance[i] < minimum)
        {
            minimum = distance[i];
            minimumIndex = i;
        }
    }

    return minimumIndex;
}


void dijkstraRecommendation(
    Book books[],
    int count,
    int sourceBookId
)
{
    /*
     * Demonstration graph.
     *
     * Nodes:
     * 1  = The Great Gatsby
     * 2  = Pride and Prejudice
     * 5  = Dune
     * 6  = The Hobbit
     * 19 = Foundation
     * 21 = Harry Potter
     *
     * Smaller weight = stronger relationship.
     */

    int graph[GRAPH_SIZE][GRAPH_SIZE] =
    {
        {0, 2, 7, 6, 8, 7},
        {2, 0, 8, 5, 9, 6},
        {7, 8, 0, 3, 1, 4},
        {6, 5, 3, 0, 4, 1},
        {8, 9, 1, 4, 0, 5},
        {7, 6, 4, 1, 5, 0}
    };

    int bookIds[GRAPH_SIZE] =
    {
        1,
        2,
        5,
        6,
        19,
        21
    };

    int distance[GRAPH_SIZE];
    int visited[GRAPH_SIZE];

    int source = -1;

    /* Convert Book ID to graph index */
    for (int i = 0; i < GRAPH_SIZE; i++)
    {
        if (bookIds[i] == sourceBookId)
        {
            source = i;
            break;
        }
    }

    if (source == -1)
    {
        printf("\nDijkstra demonstration supports IDs:\n");
        printf("1, 2, 5, 6, 19, 21\n");
        return;
    }

    /* Initialize */
    for (int i = 0; i < GRAPH_SIZE; i++)
    {
        distance[i] = INF;
        visited[i] = 0;
    }

    distance[source] = 0;

    /* Dijkstra */
    for (int step = 0; step < GRAPH_SIZE - 1; step++)
    {
        int u = findMinimumDistance(
            distance,
            visited,
            GRAPH_SIZE
        );

        if (u == -1)
        {
            break;
        }

        visited[u] = 1;

        for (int v = 0; v < GRAPH_SIZE; v++)
        {
            if (
                !visited[v] &&
                graph[u][v] != 0 &&
                distance[u] != INF &&
                distance[u] + graph[u][v] < distance[v]
            )
            {
                distance[v] =
                    distance[u] + graph[u][v];
            }
        }
    }

    printf("\n========================================\n");
    printf("   DIJKSTRA GRAPH RECOMMENDATION\n");
    printf("========================================\n");

    printf("Starting Book ID: %d\n", sourceBookId);

    /* Find source title */
    for (int i = 0; i < count; i++)
    {
        if (books[i].id == sourceBookId)
        {
            printf("Selected Book: %s\n", books[i].title);
            break;
        }
    }

    printf("\nRelated Books:\n\n");

    int printed[GRAPH_SIZE] = {0};

    printed[source] = 1;

    /*
     * Display books from smallest graph distance
     * to largest.
     */
    for (int rank = 1; rank < GRAPH_SIZE; rank++)
    {
        int bestIndex = -1;
        int bestDistance = INF;

        for (int i = 0; i < GRAPH_SIZE; i++)
        {
            if (
                !printed[i] &&
                distance[i] < bestDistance
            )
            {
                bestIndex = i;
                bestDistance = distance[i];
            }
        }

        if (bestIndex == -1)
        {
            break;
        }

        printed[bestIndex] = 1;

        for (int i = 0; i < count; i++)
        {
            if (books[i].id == bookIds[bestIndex])
            {
                printf(
                    "%d. %s\n",
                    rank,
                    books[i].title
                );

                printf(
                    "   Genre: %s\n",
                    books[i].genre
                );

                printf(
                    "   Rating: %.1f\n",
                    books[i].rating
                );

                printf(
                    "   Graph Distance: %d\n\n",
                    distance[bestIndex]
                );

                break;
            }
        }
    }

    printf("----------------------------------------\n");
    printf("Algorithm: Dijkstra Shortest Path\n");
    printf("Complexity: O(V^2)\n");
    printf("Use: Graph-based book recommendation\n");
}