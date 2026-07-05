#include "card.h"
#include <assert.h>
#include <stdio.h>

char value_letter(card_t c) {
  assert(c.value >= 2 && c.value <= 14);
  switch (c.value) {
    case 14: return 'A';
    case 13: return 'K';
    case 12: return 'Q';
    case 11: return 'J';
    case 10: return '0'; /* course convention: '0' prints for ten */
    default: return (char)('0' + c.value);
  }
}

char suit_letter(card_t c) {
  switch (c.suit) {
    case SPADES:   return 's';
    case HEARTS:   return 'h';
    case DIAMONDS: return 'd';
    case CLUBS:    return 'c';
    default:       return '?';
  }
}

void print_card(card_t c) {
  printf("%c%c", value_letter(c), suit_letter(c));
}

card_t card_from_letters(char value_let, char suit_let) {
  card_t temp;
  switch (value_let) {
    case 'A': temp.value = 14; break;
    case 'K': temp.value = 13; break;
    case 'Q': temp.value = 12; break;
    case 'J': temp.value = 11; break;
    case '0': temp.value = 10; break;
    case 'T': case 't': temp.value = 10; break; /* 'T' accepted as ten alias */
    default:  temp.value = (unsigned)(value_let - '0'); break;
  }
  switch (suit_let) {
    case 's': temp.suit = SPADES;   break;
    case 'h': temp.suit = HEARTS;   break;
    case 'd': temp.suit = DIAMONDS; break;
    case 'c': temp.suit = CLUBS;    break;
    default:  temp.suit = NUM_SUITS; break;
  }
  return temp;
}

card_t card_from_num(unsigned c) {
  card_t temp;
  assert(c < 52);
  temp.suit = (suit_t)(c / 13);
  temp.value = (c % 13) + 2;
  return temp;
}
