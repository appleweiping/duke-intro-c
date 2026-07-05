/*
 * main.c -- Monte Carlo poker win-probability estimator.
 *
 * Capstone driver for the Duke Intro C Specialization poker project.
 *
 * Usage:
 *   poker <hands_file> [board_file] [n_trials] [board_size] [seed]
 *
 *   hands_file : one player hand per line, e.g. "As Ks"
 *   board_file : (optional) committed community cards on one line; use "-"
 *                for none
 *   n_trials   : number of simulations (default 100000)
 *   board_size : total community cards to deal to (default 5 = Hold'em)
 *   seed       : RNG seed (default: fixed 12345 for reproducibility)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../cards/card.h"
#include "../cards/deck.h"
#include "input.h"
#include "poker.h"
#include "eval.h"

static void print_hand(const deck_t *h) {
  for (size_t i = 0; i < h->n_cards; i++) {
    if (i) printf(" ");
    print_card(*h->cards[i]);
  }
}

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr,
            "Usage: %s <hands_file> [board_file|-] [n_trials] [board_size] [seed]\n",
            argv[0]);
    return 1;
  }

  const char *hands_path = argv[1];
  const char *board_path = (argc > 2 && strcmp(argv[2], "-") != 0) ? argv[2] : NULL;
  size_t n_trials = (argc > 3) ? (size_t)strtoul(argv[3], NULL, 10) : 100000;
  size_t board_size = (argc > 4) ? (size_t)strtoul(argv[4], NULL, 10) : 5;
  unsigned seed = (argc > 5) ? (unsigned)strtoul(argv[5], NULL, 10) : 12345u;
  srand(seed);

  FILE *hf = fopen(hands_path, "r");
  if (!hf) { perror(hands_path); return 1; }
  size_t n_hands = 0;
  deck_t *hands = read_input(hf, &n_hands);
  fclose(hf);
  if (n_hands < 2) {
    fprintf(stderr, "Need at least 2 hands, got %zu\n", n_hands);
    return 1;
  }

  deck_t board = new_deck();
  int have_board = 0;
  if (board_path) {
    FILE *bf = fopen(board_path, "r");
    if (!bf) { perror(board_path); return 1; }
    char buf[512];
    if (fgets(buf, sizeof(buf), bf)) {
      board = hand_from_string(buf);
      have_board = 1;
    }
    fclose(bf);
  }

  printf("Monte Carlo poker simulation\n");
  printf("  trials=%zu  board_size=%zu  seed=%u\n", n_trials, board_size, seed);
  for (size_t p = 0; p < n_hands; p++) {
    printf("  Player %zu: ", p + 1);
    print_hand(&hands[p]);
    printf("\n");
  }
  if (have_board && board.n_cards > 0) {
    printf("  Board (fixed): ");
    print_hand(&board);
    printf("\n");
  }
  printf("\n");

  player_stats_t *stats = malloc(n_hands * sizeof(*stats));
  run_montecarlo(hands, n_hands, have_board ? &board : NULL, board_size,
                 n_trials, stats);

  printf("Results (%zu trials):\n", n_trials);
  printf("  %-8s %8s %8s %9s\n", "Player", "Win%", "Tie%", "Equity%");
  for (size_t p = 0; p < n_hands; p++) {
    double win = 100.0 * stats[p].wins / stats[p].total;
    double tie = 100.0 * stats[p].ties / stats[p].total;
    double equity = win + tie; /* approximate equity share */
    printf("  P%-7zu %7.2f%% %7.2f%% %8.2f%%\n", p + 1, win, tie, equity);
  }

  free(stats);
  for (size_t p = 0; p < n_hands; p++) free_deck(&hands[p]);
  free(hands);
  if (have_board) free_deck(&board);
  return 0;
}
