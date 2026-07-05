/* Tests for card.c and deck.c */
#include "test_util.h"
#include "../cards/card.h"
#include "../cards/deck.h"
#include <stdlib.h>

static void test_card_from_num(void) {
  card_t c0 = card_from_num(0);
  CHECK_EQ_INT(c0.suit, SPADES);
  CHECK_EQ_INT(c0.value, 2);

  card_t c12 = card_from_num(12);   /* last spade: value 14 (ace) */
  CHECK_EQ_INT(c12.suit, SPADES);
  CHECK_EQ_INT(c12.value, 14);

  card_t c13 = card_from_num(13);   /* first heart: value 2 */
  CHECK_EQ_INT(c13.suit, HEARTS);
  CHECK_EQ_INT(c13.value, 2);

  card_t c51 = card_from_num(51);   /* last club: ace */
  CHECK_EQ_INT(c51.suit, CLUBS);
  CHECK_EQ_INT(c51.value, 14);
}

static void test_card_letters(void) {
  card_t as = card_from_letters('A', 's');
  CHECK_EQ_INT(as.value, 14);
  CHECK_EQ_INT(as.suit, SPADES);
  CHECK_EQ_INT(value_letter(as), 'A');
  CHECK_EQ_INT(suit_letter(as), 's');

  card_t ten = card_from_letters('0', 'h'); /* '0' means ten */
  CHECK_EQ_INT(ten.value, 10);
  CHECK_EQ_INT(value_letter(ten), '0');

  card_t k = card_from_letters('K', 'd');
  CHECK_EQ_INT(k.value, 13);
  CHECK_EQ_INT(suit_letter(k), 'd');

  card_t seven = card_from_letters('7', 'c');
  CHECK_EQ_INT(seven.value, 7);
  CHECK_EQ_INT(value_letter(seven), '7');
}

static void test_deck_build(void) {
  deck_t *d = build_deck();
  CHECK_EQ_INT(d->n_cards, 52);
  /* full deck contains each card exactly once: count by value*suit */
  int seen[52] = {0};
  for (size_t i = 0; i < d->n_cards; i++) {
    int idx = (int)d->cards[i]->suit * 13 + (int)d->cards[i]->value - 2;
    CHECK(idx >= 0 && idx < 52);
    seen[idx]++;
  }
  for (int i = 0; i < 52; i++) CHECK_EQ_INT(seen[i], 1);
  free_deck(d);
  free(d);
}

static void test_deck_add(void) {
  deck_t d = new_deck();
  CHECK_EQ_INT(d.n_cards, 0);
  for (unsigned i = 0; i < 20; i++) {
    add_card_to(&d, card_from_num(i));
  }
  CHECK_EQ_INT(d.n_cards, 20);
  CHECK_EQ_INT(d.cards[5]->value, card_from_num(5).value);
  free_deck(&d);
}

static void test_shuffle_preserves_cards(void) {
  deck_t *d = build_deck();
  srand(42);
  shuffle(d);
  CHECK_EQ_INT(d->n_cards, 52);
  int seen[52] = {0};
  for (size_t i = 0; i < d->n_cards; i++) {
    int idx = (int)d->cards[i]->suit * 13 + (int)d->cards[i]->value - 2;
    seen[idx]++;
  }
  for (int i = 0; i < 52; i++) CHECK_EQ_INT(seen[i], 1);
  free_deck(d);
  free(d);
}

int main(void) {
  test_card_from_num();
  test_card_letters();
  test_deck_build();
  test_deck_add();
  test_shuffle_preserves_cards();
  TEST_SUMMARY();
  return TEST_EXIT_CODE();
}
