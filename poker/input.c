#include "input.h"
#include <assert.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

deck_t hand_from_string(const char *str) {
  deck_t hand = new_deck();
  const char *p = str;
  while (*p) {
    while (*p && (isspace((unsigned char)*p) || *p == ',')) p++;
    if (!*p) break;
    char value_let = *p++;
    if (!*p) break;
    char suit_let = *p++;
    card_t c = card_from_letters(value_let, suit_let);
    add_card_to(&hand, c);
  }
  return hand;
}

deck_t *read_input(FILE *f, size_t *n_hands) {
  assert(f != NULL && n_hands != NULL);
  size_t cap = 4;
  size_t count = 0;
  deck_t *hands = malloc(cap * sizeof(*hands));
  assert(hands != NULL);

  char *line = NULL;
  size_t linecap = 0;
  char buf[512];
  (void)line;
  (void)linecap;

  while (fgets(buf, sizeof(buf), f)) {
    /* skip blank / whitespace-only lines */
    int has_content = 0;
    for (char *q = buf; *q; q++) {
      if (!isspace((unsigned char)*q)) { has_content = 1; break; }
    }
    if (!has_content) continue;
    if (count == cap) {
      cap *= 2;
      deck_t *grown = realloc(hands, cap * sizeof(*hands));
      assert(grown != NULL);
      hands = grown;
    }
    hands[count++] = hand_from_string(buf);
  }
  *n_hands = count;
  return hands;
}

void remove_used_cards(deck_t *full_deck, const deck_t *used) {
  assert(full_deck != NULL && used != NULL);
  for (size_t u = 0; u < used->n_cards; u++) {
    card_t target = *used->cards[u];
    for (size_t i = 0; i < full_deck->n_cards; i++) {
      if (full_deck->cards[i]->value == target.value &&
          full_deck->cards[i]->suit == target.suit) {
        card_t *doomed = full_deck->cards[i];
        /* shift the tail down to fill the gap, then free the removed card
         * last so no dangling pointer is ever left in the array. */
        for (size_t j = i; j + 1 < full_deck->n_cards; j++) {
          full_deck->cards[j] = full_deck->cards[j + 1];
        }
        full_deck->n_cards--;
        full_deck->cards[full_deck->n_cards] = NULL;
        free(doomed);
        break;
      }
    }
  }
}
