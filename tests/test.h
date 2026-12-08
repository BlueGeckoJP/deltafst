#ifndef DFST_TEST_H
#define DFST_TEST_H

#include <stdio.h>

static const char* const default_excludes[] = {".ssh", ".env", "*.pem", NULL};
static const char* const empty_excludes[] = {NULL};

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
