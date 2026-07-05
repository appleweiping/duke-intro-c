#ifndef EVAL_H
#define EVAL_H

#include <sys/types.h>  /* ssize_t */
#include "../cards/card.h"
#include "../cards/deck.h"

/*
 * eval.h -- poker hand evaluation.
 *
 * Independent reimplementation of the hand-evaluation logic from the Duke
 * Intro C Specialization project c3prj2_eval. A hand is a deck_t of any
 * size >= 5; the best 5-card ranking is computed from all the cards.
 */

typedef enum {
  STRAIGHT_FLUSH  = 8,
  FOUR_OF_A_KIND  = 7,
  FULL_HOUSE      = 6,
  FLUSH           = 5,
  STRAIGHT        = 4,
  THREE_OF_A_KIND = 3,
  TWO_PAIR        = 2,
  PAIR            = 1,
  HIGH_CARD       = 0
} hand_ranking_t;

typedef struct hand_eval_tag {
  hand_ranking_t ranking; /* what category the hand is */
  card_t cards[5];        /* the 5 significant cards, most significant first */
} hand_eval_t;

/* qsort comparator: order card pointers by value descending, then suit
 * ascending. Returns <0, 0, >0. */
int card_ptr_comp(const void *vp1, const void *vp2);

/* Return the suit that appears 5+ times in the (already value-sorted) hand,
 * or NUM_SUITS if there is no flush. */
suit_t flush_suit(const deck_t *hand);

/* Return the largest entry in the match-count array. */
unsigned get_largest_element(const unsigned *arr, size_t n);

/* Return the index of the first value with match count == n, searching
 * from index start_index forward; returns -1 if none. */
size_t get_match_index(const unsigned *match_counts, size_t n_cards,
                       unsigned n);

/* Beginning at start_index and moving toward higher indices, find the next
 * card whose suit == fs (or any suit if fs == NUM_SUITS); return its index,
 * or -1 if none. */
ssize_t find_secondary_pair(const deck_t *hand, const unsigned *match_counts,
                            size_t match_idx);

/* Detect a straight of length n starting at index index in the sorted hand.
 * If fs != NUM_SUITS, only cards of suit fs count (for straight flush).
 * Returns 1 for straight, 0 for none, -1 for an ace-low wrap needed. */
int is_n_length_straight_at(const deck_t *hand, size_t index, suit_t fs,
                            size_t n);

/* Wrapper: check for a 5-card straight at index (handles ace-low). */
int is_straight_at(const deck_t *hand, size_t index, suit_t fs);

/* Allocate and populate an array where entry i is the number of cards in the
 * hand sharing the value of hand->cards[i]. Caller frees. */
unsigned *get_match_counts(const deck_t *hand);

/* Full evaluation: sort a copy of the hand and classify it. */
hand_eval_t evaluate_hand(const deck_t *hand);

/* Compare two hands. Return >0 if hand1 wins, <0 if hand2 wins, 0 tie. */
int compare_hands(const deck_t *hand1, const deck_t *hand2);

/* Human-readable name for a ranking, e.g. "Full House". */
const char *ranking_to_string(hand_ranking_t r);

#endif /* EVAL_H */
