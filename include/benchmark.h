#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "library.h"

/* Compare sorting algorithms */
void runAlgorithmBenchmark(Book books[], int count);

/* Required demonstration scenarios */
void runNormalScenario(Book books[], int count);
void runCapacityShockScenario(Book books[], int count);
void runStressTest(void);

#endif