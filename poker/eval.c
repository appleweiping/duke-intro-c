#include "eval.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int card_ptr_comp(const void *vp1, const void *vp2) {
  const card_t *const *cp1 = vp1;
  const card_t *const *cp2 = vp2;
  const card_t *c1 = *cp1;
  const card_t *c2 = *cp2;
  if (c1->value > c2->value) return -1;
  if (c1->value < c2->value) return 1;
  if (c1->suit < c2->suit) return -1;
  if (c1->suit > c2->suit) return 1;
  return 0;
}

suit_t flush_suit(const deck_t *hand) {
  unsigned counts[NUM_SUITS] = {0};
  for (size_t i = 0; i < hand->n_cards; i++) {
    counts[hand->cards[i]->suit]++;
  }
  for (suit_t s = 0; s < NUM_SUITS; s++) {
    if (counts[s] >= 5) return s;
  }
  return NUM_SUITS;
}

unsigned get_largest_element(const unsigned *arr, size_t n) {
  unsigned max = 0;
  for (size_t i = 0; i < n; i++) {
    if (arr[i] > max) max = arr[i];
  }
  return max;
}

size_t get_match_index(const unsigned *match_counts, size_t n_cards,
                       unsigned n) {
  for (size_t i = 0; i < n_cards; i++) {
    if (match_counts[i] == n) return i;
  }
  return (size_t)-1;
}

ssize_t find_secondary_pair(const deck_t *hand, const unsigned *match_counts,
                            size_t match_idx) {
  unsigned target_value = hand->cards[match_idx]->value;
  for (size_t i = 0; i < hand->n_cards; i++) {
    if (match_counts[i] > 1 && hand->cards[i]->value != target_value) {
      return (ssize_t)i;
    }
  }
  return -1;
}

int is_n_length_straight_at(const deck_t *hand, size_t index, suit_t fs,
                            size_t n) {
  /* hand is sorted value-descending. Walk forward collecting cards of the
   * required suit whose values step down by exactly one. */
  size_t found = 1;
  unsigned expected = hand->cards[index]->value - 1;
  size_t i = index + 1;
  while (i < hand->n_cards && found < n) {
    card_t *c = hand->cards[i];
    if (fs != NUM_SUITS && c->suit != fs) { i++; continue; }
    if (c->value == expected) {
      found++;
      expected--;
    } else if (c->value < expected) {
      /* gap: no straight starting here */
      return 0;
    }
    /* c->value > expected means duplicate value, skip it */
    i++;
  }
  return (found >= n) ? 1 : 0;
}

int is_straight_at(const deck_t *hand, size_t index, suit_t fs) {
  if (hand->n_cards == 0) return 0;
  /* Ace-low case: if the top card at this index is an ace, an A-2-3-4-5
   * straight is possible with the ace acting as value 1. Detect the 5-4-3-2
   * run at the bottom and confirm an ace of the right suit exists. */
  if (hand->cards[index]->value == 14) {
    /* Look for a 5 (of suit fs if flush) that begins 5-4-3-2. */
    for (size_t j = 0; j < hand->n_cards; j++) {
      if (hand->cards[j]->value != 5) continue;
      if (fs != NUM_SUITS && hand->cards[j]->suit != fs) continue;
      if (is_n_length_straight_at(hand, j, fs, 4)) {
        /* need the ace itself to match fs when checking a straight flush */
        if (fs == NUM_SUITS) return 1;
        if (hand->cards[index]->suit == fs) return 1;
      }
    }
    /* also try the normal (ace-high) straight from the ace */
    return is_n_length_straight_at(hand, index, fs, 5);
  }
  return is_n_length_straight_at(hand, index, fs, 5);
}

unsigned *get_match_counts(const deck_t *hand) {
  unsigned *counts = malloc(hand->n_cards * sizeof(*counts));
  assert(counts != NULL);
  for (size_t i = 0; i < hand->n_cards; i++) {
    unsigned c = 0;
    for (size_t j = 0; j < hand->n_cards; j++) {
      if (hand->cards[j]->value == hand->cards[i]->value) c++;
    }
    counts[i] = c;
  }
  return counts;
}

/* Copy the 5 significant cards for an n-of-a-kind ranking. The primary group
 * (of size group_size) leads, then the highest remaining kickers. */
static void fill_group_first(hand_eval_t *ans, const deck_t *sorted,
                             const unsigned *counts, unsigned group_size) {
  size_t out = 0;
  size_t start = get_match_index(counts, sorted->n_cards, group_size);
  for (size_t i = start; i < sorted->n_cards && out < group_size; i++) {
    if (sorted->cards[i]->value == sorted->cards[start]->value) {
      ans->cards[out++] = *sorted->cards[i];
    }
  }
  unsigned primary_value = sorted->cards[start]->value;
  for (size_t i = 0; i < sorted->n_cards && out < 5; i++) {
    if (sorted->cards[i]->value != primary_value) {
      ans->cards[out++] = *sorted->cards[i];
    }
  }
}

/* Deep-copy a hand into a fresh deck of independent card pointers, then sort
 * it value-descending. Caller frees with free_deck + free. */
static deck_t *sorted_copy(const deck_t *hand) {
  deck_t *s = malloc(sizeof(*s));
  assert(s != NULL);
  *s = new_deck();
  for (size_t i = 0; i < hand->n_cards; i++) {
    add_card_to(s, *hand->cards[i]);
  }
  qsort(s->cards, s->n_cards, sizeof(s->cards[0]), card_ptr_comp);
  return s;
}

hand_eval_t evaluate_hand(const deck_t *hand) {
  deck_t *sorted = sorted_copy(hand);
  hand_eval_t ans;
  memset(&ans, 0, sizeof(ans));

  suit_t fs = flush_suit(sorted);

  /* Straight flush: a straight within the flush suit. */
  if (fs != NUM_SUITS) {
    for (size_t i = 0; i < sorted->n_cards; i++) {
      if (sorted->cards[i]->suit != fs) continue;
      if (is_straight_at(sorted, i, fs)) {
        ans.ranking = STRAIGHT_FLUSH;
        /* ace-low wheel: top card is an ace but no ace-high run exists */
        int ace_low = (sorted->cards[i]->value == 14 &&
                       !is_n_length_straight_at(sorted, i, fs, 5));
        size_t out = 0;
        unsigned expected = ace_low ? 5 : sorted->cards[i]->value;
        for (size_t j = 0; j < sorted->n_cards && out < 5; j++) {
          if (sorted->cards[j]->suit == fs &&
              sorted->cards[j]->value == expected) {
            ans.cards[out++] = *sorted->cards[j];
            if (out == 4 && ace_low) {
              /* 5-4-3-2 collected; the ace plays low as the 5th card */
              for (size_t k = 0; k < sorted->n_cards; k++) {
                if (sorted->cards[k]->suit == fs &&
                    sorted->cards[k]->value == 14) {
                  ans.cards[out++] = *sorted->cards[k];
                  break;
                }
              }
              break;
            }
            expected--;
          }
        }
        if (out == 5) goto done;
      }
    }
  }

  unsigned *counts = get_match_counts(sorted);
  unsigned largest = get_largest_element(counts, sorted->n_cards);

  if (largest == 4) {
    ans.ranking = FOUR_OF_A_KIND;
    fill_group_first(&ans, sorted, counts, 4);
    free(counts);
    goto done;
  }

  if (largest == 3) {
    /* full house? need a separate pair or trips */
    size_t trip_idx = get_match_index(counts, sorted->n_cards, 3);
    ssize_t pair_idx = find_secondary_pair(sorted, counts, trip_idx);
    if (pair_idx >= 0) {
      ans.ranking = FULL_HOUSE;
      size_t out = 0;
      unsigned trip_val = sorted->cards[trip_idx]->value;
      unsigned pair_val = sorted->cards[pair_idx]->value;
      for (size_t i = 0; i < sorted->n_cards && out < 3; i++)
        if (sorted->cards[i]->value == trip_val) ans.cards[out++] = *sorted->cards[i];
      for (size_t i = 0; i < sorted->n_cards && out < 5; i++)
        if (sorted->cards[i]->value == pair_val) ans.cards[out++] = *sorted->cards[i];
      free(counts);
      goto done;
    }
  }

  if (fs != NUM_SUITS) {
    ans.ranking = FLUSH;
    size_t out = 0;
    for (size_t i = 0; i < sorted->n_cards && out < 5; i++) {
      if (sorted->cards[i]->suit == fs) ans.cards[out++] = *sorted->cards[i];
    }
    free(counts);
    goto done;
  }

  for (size_t i = 0; i < sorted->n_cards; i++) {
    if (is_straight_at(sorted, i, NUM_SUITS)) {
      ans.ranking = STRAIGHT;
      int ace_low = (sorted->cards[i]->value == 14 &&
                     !is_n_length_straight_at(sorted, i, NUM_SUITS, 5));
      size_t out = 0;
      unsigned expected = ace_low ? 5 : sorted->cards[i]->value;
      for (size_t j = 0; j < sorted->n_cards && out < 5; j++) {
        if (sorted->cards[j]->value == expected) {
          ans.cards[out++] = *sorted->cards[j];
          if (out == 4 && ace_low) {
            for (size_t k = 0; k < sorted->n_cards; k++) {
              if (sorted->cards[k]->value == 14) {
                ans.cards[out++] = *sorted->cards[k];
                break;
              }
            }
            break;
          }
          expected--;
        }
      }
      if (out == 5) { free(counts); goto done; }
    }
  }

  if (largest == 3) {
    ans.ranking = THREE_OF_A_KIND;
    fill_group_first(&ans, sorted, counts, 3);
    free(counts);
    goto done;
  }

  if (largest == 2) {
    size_t first_pair = get_match_index(counts, sorted->n_cards, 2);
    ssize_t second_pair = find_secondary_pair(sorted, counts, first_pair);
    if (second_pair >= 0) {
      ans.ranking = TWO_PAIR;
      size_t out = 0;
      unsigned v1 = sorted->cards[first_pair]->value;
      unsigned v2 = sorted->cards[second_pair]->value;
      for (size_t i = 0; i < sorted->n_cards && out < 2; i++)
        if (sorted->cards[i]->value == v1) ans.cards[out++] = *sorted->cards[i];
      for (size_t i = 0; i < sorted->n_cards && out < 4; i++)
        if (sorted->cards[i]->value == v2) ans.cards[out++] = *sorted->cards[i];
      for (size_t i = 0; i < sorted->n_cards && out < 5; i++)
        if (sorted->cards[i]->value != v1 && sorted->cards[i]->value != v2) {
          ans.cards[out++] = *sorted->cards[i];
          break;
        }
      free(counts);
      goto done;
    }
    ans.ranking = PAIR;
    fill_group_first(&ans, sorted, counts, 2);
    free(counts);
    goto done;
  }

  ans.ranking = HIGH_CARD;
  for (size_t i = 0; i < 5 && i < sorted->n_cards; i++) {
    ans.cards[i] = *sorted->cards[i];
  }
  free(counts);

done:
  free_deck(sorted);
  free(sorted);
  return ans;
}

int compare_hands(const deck_t *hand1, const deck_t *hand2) {
  hand_eval_t e1 = evaluate_hand(hand1);
  hand_eval_t e2 = evaluate_hand(hand2);
  if (e1.ranking != e2.ranking) {
    return (int)e1.ranking - (int)e2.ranking;
  }
  for (int i = 0; i < 5; i++) {
    if (e1.cards[i].value != e2.cards[i].value) {
      return (int)e1.cards[i].value - (int)e2.cards[i].value;
    }
  }
  return 0;
}

const char *ranking_to_string(hand_ranking_t r) {
  switch (r) {
    case STRAIGHT_FLUSH:  return "Straight Flush";
    case FOUR_OF_A_KIND:  return "Four of a Kind";
    case FULL_HOUSE:      return "Full House";
    case FLUSH:           return "Flush";
    case STRAIGHT:        return "Straight";
    case THREE_OF_A_KIND: return "Three of a Kind";
    case TWO_PAIR:        return "Two Pair";
    case PAIR:            return "Pair";
    case HIGH_CARD:       return "High Card";
    default:              return "Unknown";
  }
}
