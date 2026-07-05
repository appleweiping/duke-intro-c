/* Tests for poker hand evaluation (eval.c) and input parsing (input.c). */
#include "test_util.h"
#include "../cards/card.h"
#include "../cards/deck.h"
#include "../poker/eval.h"
#include "../poker/input.h"
#include <stdlib.h>

static hand_ranking_t rank_of(const char *s) {
  deck_t h = hand_from_string(s);
  hand_eval_t e = evaluate_hand(&h);
  hand_ranking_t r = e.ranking;
  free_deck(&h);
  return r;
}

static void test_rankings(void) {
  /* Each classic 5-card hand. Card token = value letter + suit letter. */
  CHECK_EQ_INT(rank_of("As Ks Qs Js 0s"), STRAIGHT_FLUSH);   /* royal */
  CHECK_EQ_INT(rank_of("9h 8h 7h 6h 5h"), STRAIGHT_FLUSH);
  CHECK_EQ_INT(rank_of("As 2s 3s 4s 5s"), STRAIGHT_FLUSH);   /* ace-low SF */
  CHECK_EQ_INT(rank_of("As Ah Ad Ac Ks"), FOUR_OF_A_KIND);
  CHECK_EQ_INT(rank_of("As Ah Ad Ks Kh"), FULL_HOUSE);
  CHECK_EQ_INT(rank_of("As Ks 9s 4s 2s"), FLUSH);
  CHECK_EQ_INT(rank_of("As Kh Qd Jc 0s"), STRAIGHT);         /* A-K-Q-J-10 */
  CHECK_EQ_INT(rank_of("As 2h 3d 4c 5s"), STRAIGHT);         /* ace-low */
  CHECK_EQ_INT(rank_of("6h 5s 4d 3c 2h"), STRAIGHT);
  CHECK_EQ_INT(rank_of("As Ah Ad Ks Qh"), THREE_OF_A_KIND);
  CHECK_EQ_INT(rank_of("As Ah Ks Kh Qd"), TWO_PAIR);
  CHECK_EQ_INT(rank_of("As Ah Ks Qh Jd"), PAIR);
  CHECK_EQ_INT(rank_of("As Kh Qd Jc 9s"), HIGH_CARD);        /* broken straight */
}

static void test_seven_card_best_five(void) {
  /* 7-card hand should find the best 5. Here a flush is present. */
  CHECK_EQ_INT(rank_of("As Ks Qs 2s 3s 7h 8d"), FLUSH);
  /* trips + pair inside 7 cards = full house */
  CHECK_EQ_INT(rank_of("As Ah Ad Ks Kh 2c 3d"), FULL_HOUSE);
  /* straight embedded in extra cards */
  CHECK_EQ_INT(rank_of("9h 8s 7d 6c 5h 2s Kd"), STRAIGHT);
}

static void test_compare(void) {
  deck_t a = hand_from_string("As Ah Ad Ac Ks"); /* quad aces */
  deck_t b = hand_from_string("Ks Kh Kd Kc As"); /* quad kings */
  CHECK(compare_hands(&a, &b) > 0);
  CHECK(compare_hands(&b, &a) < 0);
  free_deck(&a); free_deck(&b);

  /* same category, kicker decides */
  deck_t c = hand_from_string("As Ah Ks Qh Jd"); /* pair aces, K kicker */
  deck_t d = hand_from_string("As Ah Ks Qh 9d"); /* pair aces, 9 kicker */
  CHECK(compare_hands(&c, &d) > 0);
  free_deck(&c); free_deck(&d);

  /* identical hands tie */
  deck_t e = hand_from_string("As Ks Qs Js 0s");
  deck_t f = hand_from_string("Ah Kh Qh Jh 0h");
  CHECK_EQ_INT(compare_hands(&e, &f), 0);
  free_deck(&e); free_deck(&f);
}

static void test_flush_beats_straight(void) {
  deck_t flush = hand_from_string("2s 5s 7s 9s Js");
  deck_t straight = hand_from_string("As Kh Qd Jc 0s");
  CHECK(compare_hands(&flush, &straight) > 0);
  free_deck(&flush); free_deck(&straight);
}

static void test_input_parse(void) {
  deck_t h = hand_from_string("As Kh Qd Jc 0s");
  CHECK_EQ_INT(h.n_cards, 5);
  CHECK_EQ_INT(h.cards[0]->value, 14);
  CHECK_EQ_INT(h.cards[0]->suit, SPADES);
  CHECK_EQ_INT(h.cards[4]->value, 10);
  free_deck(&h);

  /* comma separated also works */
  deck_t h2 = hand_from_string("2c,3d,4h");
  CHECK_EQ_INT(h2.n_cards, 3);
  free_deck(&h2);
}

static void test_remove_used(void) {
  deck_t *full = build_deck();
  deck_t used = hand_from_string("As Kh");
  size_t before = full->n_cards;
  remove_used_cards(full, &used);
  CHECK_EQ_INT(full->n_cards, before - 2);
  /* verify the two cards are gone */
  for (size_t i = 0; i < full->n_cards; i++) {
    CHECK(!(full->cards[i]->value == 14 && full->cards[i]->suit == SPADES));
    CHECK(!(full->cards[i]->value == 13 && full->cards[i]->suit == HEARTS));
  }
  free_deck(&used);
  free_deck(full);
  free(full);
}

int main(void) {
  test_rankings();
  test_seven_card_best_five();
  test_compare();
  test_flush_beats_straight();
  test_input_parse();
  test_remove_used();
  TEST_SUMMARY();
  return TEST_EXIT_CODE();
}
