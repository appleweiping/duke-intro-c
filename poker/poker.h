#ifndef POKER_H
#define POKER_H

#include <stddef.h>
#include "../cards/deck.h"

/*
 * poker.h -- Monte Carlo simulation of poker win probabilities.
 *
 * This is the capstone of the Duke Intro C Specialization (project
 * c4prj3_finish): given a set of players' starting hands plus optional
 * fixed future/community cards, deal the remaining community cards from a
 * shuffled deck many times and estimate each player's chance of winning.
 */

/* Per-player running tally across simulations. */
typedef struct {
  size_t wins;
  size_t ties;
  size_t total;
} player_stats_t;

/*
 * Run n_trials simulations.
 *   hands       : array of n_hands players' starting hands
 *   future_cards: cards already committed to the board (may be empty)
 *   n_future    : total board size to deal to (e.g. 5 for Texas Hold'em)
 *   stats       : output array of length n_hands (caller allocates)
 */
void run_montecarlo(const deck_t *hands, size_t n_hands,
                    const deck_t *future_cards, size_t n_future,
                    size_t n_trials, player_stats_t *stats);

#endif /* POKER_H */
