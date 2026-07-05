#ifndef CARD_H
#define CARD_H

/*
 * card.h -- playing-card representation.
 *
 * Independent reimplementation of the card data type introduced in the
 * Duke "Introductory C Programming" Specialization (Coursera), course 2
 * project c2prj1_cards. Cards are numbered 0..51; value 2..14 (14 = ace),
 * suit 0..3. See README for full credit.
 */

typedef enum {
  SPADES,
  HEARTS,
  DIAMONDS,
  CLUBS,
  NUM_SUITS
} suit_t;

typedef struct card_tag {
  unsigned value; /* 2..14, where 11=J 12=Q 13=K 14=A */
  suit_t suit;
} card_t;

/* Return the printable character for a card's value:
 * '2'..'9', '0' for ten, 'J','Q','K','A'. */
char value_letter(card_t c);

/* Return the printable character for a card's suit: 's','h','d','c'. */
char suit_letter(card_t c);

/* Print a single card as two characters (value then suit) to stdout. */
void print_card(card_t c);

/* Build a card_t from a value (2..14) and a suit. */
card_t card_from_letters(char value_let, char suit_let);

/* Build a card_t from its number 0..51.
 * Number layout: c = 13*suit + (value-2). */
card_t card_from_num(unsigned c);

#endif /* CARD_H */
