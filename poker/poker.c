#include "poker.h"
#include "eval.h"
#include "input.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

/* Combine a player's hole cards with the board into one evaluatable hand. */
static deck_t combine(const deck_t *hole, const deck_t *board) {
  deck_t h = new_deck();
  for (size_t i = 0; i < hole->n_cards; i++) add_card_to(&h, *hole->cards[i]);
  for (size_t i = 0; i < board->n_cards; i++) add_card_to(&h, *board->cards[i]);
  return h;
}

void run_montecarlo(const deck_t *hands, size_t n_hands,
                    const deck_t *future_cards, size_t n_future,
                    size_t n_trials, player_stats_t *stats) {
  assert(hands != NULL && stats != NULL);
  for (size_t p = 0; p < n_hands; p++) {
    stats[p].wins = 0;
    stats[p].ties = 0;
    stats[p].total = 0;
  }

  /* Build the pool of cards not held by any player and not already on the
   * board -- these are the ones we deal randomly each trial. */
  deck_t used = new_deck();
  for (size_t p = 0; p < n_hands; p++)
    for (size_t i = 0; i < hands[p].n_cards; i++)
      add_card_to(&used, *hands[p].cards[i]);
  if (future_cards) {
    for (size_t i = 0; i < future_cards->n_cards; i++)
      add_card_to(&used, *future_cards->cards[i]);
  }

  size_t committed_board = future_cards ? future_cards->n_cards : 0;
  size_t to_deal = (n_future > committed_board) ? n_future - committed_board : 0;

  for (size_t t = 0; t < n_trials; t++) {
    deck_t *pool = build_deck();
    remove_used_cards(pool, &used);
    shuffle(pool);

    /* board = committed future cards + freshly dealt cards */
    deck_t board = new_deck();
    if (future_cards)
      for (size_t i = 0; i < future_cards->n_cards; i++)
        add_card_to(&board, *future_cards->cards[i]);
    for (size_t i = 0; i < to_deal && i < pool->n_cards; i++)
      add_card_to(&board, *pool->cards[i]);

    /* evaluate each player and find the best */
    int best_players[64];
    size_t n_best = 0;
    deck_t best_hand = combine(&hands[0], &board);
    best_players[n_best++] = 0;

    for (size_t p = 1; p < n_hands; p++) {
      deck_t ph = combine(&hands[p], &board);
      int cmp = compare_hands(&ph, &best_hand);
      if (cmp > 0) {
        free_deck(&best_hand);
        best_hand = ph;
        n_best = 0;
        best_players[n_best++] = (int)p;
      } else if (cmp == 0) {
        if (n_best < 64) best_players[n_best++] = (int)p;
        free_deck(&ph);
      } else {
        free_deck(&ph);
      }
    }
    free_deck(&best_hand);

    for (size_t p = 0; p < n_hands; p++) stats[p].total++;
    if (n_best == 1) {
      stats[best_players[0]].wins++;
    } else {
      for (size_t b = 0; b < n_best; b++) stats[best_players[b]].ties++;
    }

    free_deck(&board);
    free_deck(pool);
    free(pool);
  }

  free_deck(&used);
}
