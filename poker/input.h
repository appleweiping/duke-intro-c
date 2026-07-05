#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>
#include "../cards/card.h"
#include "../cards/deck.h"

/*
 * input.h -- reading poker hands and future community cards from text.
 *
 * Reimplements the parsing project c4prj2_input from the Duke Intro C
 * Specialization. Each input line is a whitespace/comma-separated list of
 * two-character card tokens, e.g. "As Kh Qd Jc 0s".
 */

/* Parse a single line of card tokens into a fresh deck_t hand. */
deck_t hand_from_string(const char *str);

/* Read all hands from an open file (one hand per line) into a heap array of
 * deck_t; *n_hands is set to the count. Caller frees each hand and the array.
 */
deck_t *read_input(FILE *f, size_t *n_hands);

/* Remove from full_deck every card that already appears in used, so the
 * remaining deck can be dealt without duplicates. */
void remove_used_cards(deck_t *full_deck, const deck_t *used);

#endif /* INPUT_H */
