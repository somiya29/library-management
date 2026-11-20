#ifndef GRAPH_H
#define GRAPH_H

#include "library.h"

#define GRAPH_SIZE 6
#define INF 999999

/*
 * Dijkstra-based related-book recommendation.
 *
 * Nodes represent selected books.
 * Edge weights represent relationship distance.
 * Smaller weight = stronger similarity.
 */
void dijkstraRecommendation(Book books[], int count, int sourceBookId);

#endif