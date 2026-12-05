#ifndef DFST_TEST_H
#define DFST_TEST_H

#include <stdio.h>

/* Number of failed CHECKs in this test program */
static int test_failures = 0;

/* If cond is false, print where and what failed, and count it */
#define CHECK(cond)                                                                                \
    do {                                                                                           \
        if (!(cond)) {                                                                             \
            fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond);               \
            test_failures++;                                                                       \
        }                                                                                          \
    } while (0)

#endif
