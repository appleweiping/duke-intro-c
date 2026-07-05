#ifndef DECK_H
#define DECK_H

#include <stddef.h>  /* size_t */
#include "card.h"

/*
 * deck.h -- a deck is a growable array of pointers to cards.
 *
 * Reimplements the deck_t type from the Duke Intro C Specialization
 * projects c3prj1_deck / c4prj1_deck. A "hand" is represented with the
 * same deck_t type (a small collection of card pointers).
 */

typedef struct deck_tag {
  card_t **cards;   /* array of pointers to heap-allocated cards */
  size_t n_cards;   /* number of cards currently in the deck */
  size_t capacity;  /* allocated slots */
} deck_t;

/* Return a fresh, empty deck (no allocation until first add). */
deck_t new_deck(void);

/* Append a heap-allocated copy of c to d, growing as needed. */
void add_card_to(deck_t *d, card_t c);

/* Build and return a full, ordered 52-card deck. */
deck_t *build_deck(void);

/* Print every card in the deck, one per line "index: XY". */
void print_deck(const deck_t *d);

/* Shuffle the deck in place using a Fisher-Yates shuffle. */
void shuffle(deck_t *d);

/* Free every card and the card array. Does NOT free d itself
 * (call free(d) separately if d was heap-allocated). */
void free_deck(deck_t *d);

#endif /* DECK_H */
