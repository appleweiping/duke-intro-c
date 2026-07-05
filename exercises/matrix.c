/*
 * matrix.c -- matrix rotation (Duke Intro C, course 3: Pointers, Arrays,
 * and Recursion). Rotate a square matrix 90 degrees clockwise in place,
 * demonstrating 2D array indexing and pointer arithmetic.
 *
 * Build: gcc -Wall -Wextra -std=c11 matrix.c -o matrix
 */
#include <stdio.h>
#include <stdlib.h>

/* Rotate an n x n matrix (row-major, flat array) 90 deg clockwise. */
static void rotate_cw(int *m, int n) {
  /* transpose then reverse each row */
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      int t = m[i * n + j];
      m[i * n + j] = m[j * n + i];
      m[j * n + i] = t;
    }
  }
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n / 2; j++) {
      int t = m[i * n + j];
      m[i * n + j] = m[i * n + (n - 1 - j)];
      m[i * n + (n - 1 - j)] = t;
    }
  }
}

static void print_matrix(const int *m, int n) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) printf("%3d ", m[i * n + j]);
    printf("\n");
  }
}

int main(void) {
  int n = 3;
  int m[9] = {1, 2, 3,
              4, 5, 6,
              7, 8, 9};
  printf("Original:\n");
  print_matrix(m, n);
  rotate_cw(m, n);
  printf("Rotated 90 CW:\n");
  print_matrix(m, n);
  /* self-check: top-left should now be old bottom-left (7) */
  if (m[0] != 7 || m[2] != 1 || m[8] != 3) {
    fprintf(stderr, "[matrix] rotation self-check FAILED\n");
    return 1;
  }
  fprintf(stderr, "[matrix] rotation self-check OK\n");
  return 0;
}
