/*
 * sorting.c -- line/number sorting (Duke Intro C, course 2 sorting project).
 *
 * Reads whitespace-separated integers from stdin, sorts them ascending with
 * an in-place implementation, and prints them one per line. Demonstrates the
 * "write a sorting algorithm" assignment from Writing/Running/Fixing Code.
 *
 * Build:  gcc -Wall -Wextra -std=c11 sorting.c -o sorting
 * Run:    echo "5 3 8 1 9 2" | ./sorting
 */
#include <stdio.h>
#include <stdlib.h>

static int int_cmp(const void *a, const void *b) {
  int x = *(const int *)a, y = *(const int *)b;
  return (x > y) - (x < y);
}

/* Reference insertion sort so results can be cross-checked against qsort. */
static void insertion_sort(int *a, size_t n) {
  for (size_t i = 1; i < n; i++) {
    int key = a[i];
    size_t j = i;
    while (j > 0 && a[j - 1] > key) {
      a[j] = a[j - 1];
      j--;
    }
    a[j] = key;
  }
}

int main(void) {
  size_t cap = 16, n = 0;
  int *nums = malloc(cap * sizeof(*nums));
  if (!nums) return 1;
  int x;
  while (scanf("%d", &x) == 1) {
    if (n == cap) {
      cap *= 2;
      int *grown = realloc(nums, cap * sizeof(*nums));
      if (!grown) { free(nums); return 1; }
      nums = grown;
    }
    nums[n++] = x;
  }

  /* verify our insertion sort agrees with the library qsort */
  int *copy = malloc(n * sizeof(*copy));
  for (size_t i = 0; i < n; i++) copy[i] = nums[i];
  insertion_sort(nums, n);
  qsort(copy, n, sizeof(*copy), int_cmp);
  int ok = 1;
  for (size_t i = 0; i < n; i++) if (nums[i] != copy[i]) ok = 0;
  free(copy);

  for (size_t i = 0; i < n; i++) printf("%d\n", nums[i]);
  fprintf(stderr, ok ? "[sorting] verified against qsort: OK\n"
                     : "[sorting] MISMATCH vs qsort\n");
  free(nums);
  return ok ? 0 : 1;
}
