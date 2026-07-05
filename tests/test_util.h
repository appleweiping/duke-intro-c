#ifndef TEST_UTIL_H
#define TEST_UTIL_H

/*
 * Minimal single-header test harness (no external deps -- GoogleTest is
 * C++-only and heavyweight for this pure-C course project, so a tiny
 * assertion macro set is used instead, mirroring the "write a test program"
 * style of the Duke Specialization's c2prj2_testing).
 */
#include <stdio.h>

static int tests_run = 0;
static int tests_failed = 0;

#define CHECK(cond)                                                    \
  do {                                                                 \
    tests_run++;                                                       \
    if (!(cond)) {                                                     \
      tests_failed++;                                                  \
      fprintf(stderr, "FAIL %s:%d: CHECK(%s)\n", __FILE__, __LINE__,   \
              #cond);                                                  \
    }                                                                  \
  } while (0)

#define CHECK_EQ_INT(a, b)                                             \
  do {                                                                 \
    tests_run++;                                                       \
    long _va = (long)(a), _vb = (long)(b);                            \
    if (_va != _vb) {                                                  \
      tests_failed++;                                                  \
      fprintf(stderr, "FAIL %s:%d: %s == %s (%ld != %ld)\n", __FILE__, \
              __LINE__, #a, #b, _va, _vb);                             \
    }                                                                  \
  } while (0)

#define TEST_SUMMARY()                                                 \
  do {                                                                 \
    printf("\n%d checks, %d failed\n", tests_run, tests_failed);       \
    if (tests_failed == 0) printf("ALL TESTS PASSED\n");               \
  } while (0)

#define TEST_EXIT_CODE() (tests_failed == 0 ? 0 : 1)

#endif /* TEST_UTIL_H */
