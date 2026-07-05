#include "deck.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

deck_t new_deck(void) {
  deck_t d;
  d.cards = NULL;
  d.n_cards = 0;
  d.capacity = 0;
  return d;
}

void add_card_to(deck_t *d, card_t c) {
  assert(d != NULL);
  if (d->n_cards == d->capacity) {
    size_t new_cap = (d->capacity == 0) ? 8 : d->capacity * 2;
    card_t **grown = realloc(d->cards, new_cap * sizeof(*grown));
    assert(grown != NULL);
    d->cards = grown;
    d->capacity = new_cap;
  }
  card_t *heap_card = malloc(sizeof(*heap_card));
  assert(heap_card != NULL);
  *heap_card = c;
  d->cards[d->n_cards] = heap_card;
  d->n_cards++;
}

deck_t *build_deck(void) {
  deck_t *d = malloc(sizeof(*d));
  assert(d != NULL);
  *d = new_deck();
  for (unsigned n = 0; n < 52; n++) {
    add_card_to(d, card_from_num(n));
  }
  return d;
}

void print_deck(const deck_t *d) {
  assert(d != NULL);
  for (size_t i = 0; i < d->n_cards; i++) {
    printf("%zu: ", i);
    print_card(*d->cards[i]);
    printf("\n");
  }
}

void shuffle(deck_t *d) {
  assert(d != NULL);
  /* Fisher-Yates: for i from n-1 downto 1, swap with random 0..i */
  for (size_t i = d->n_cards; i-- > 1;) {
    size_t j = (size_t)(rand() % (int)(i + 1));
    card_t *tmp = d->cards[i];
    d->cards[i] = d->cards[j];
    d->cards[j] = tmp;
  }
}

void free_deck(deck_t *d) {
  if (d == NULL) return;
  for (size_t i = 0; i < d->n_cards; i++) {
    free(d->cards[i]);
  }
  free(d->cards);
  d->cards = NULL;
  d->n_cards = 0;
  d->capacity = 0;
}
