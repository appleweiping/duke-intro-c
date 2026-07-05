# Duke Intro C Specialization -- build all targets and run tests.
# Toolchain: MSYS2 gcc (Windows). Works with any C11 gcc/clang.

CC      ?= gcc
CFLAGS  ?= -Wall -Wextra -std=c11 -O2
BIN     := bin

CARD_SRC := cards/card.c cards/deck.c
POKER_SRC := poker/eval.c poker/input.c poker/poker.c

.PHONY: all test clean run-demo

all: $(BIN)/poker $(BIN)/sorting $(BIN)/retirement $(BIN)/matrix \
     $(BIN)/test_cards $(BIN)/test_eval

$(BIN):
	mkdir -p $(BIN)

$(BIN)/poker: poker/main.c $(POKER_SRC) $(CARD_SRC) | $(BIN)
	$(CC) $(CFLAGS) $^ -o $@

$(BIN)/sorting: exercises/sorting.c | $(BIN)
	$(CC) $(CFLAGS) $< -o $@

$(BIN)/retirement: exercises/retirement.c | $(BIN)
	$(CC) $(CFLAGS) $< -o $@

$(BIN)/matrix: exercises/matrix.c | $(BIN)
	$(CC) $(CFLAGS) $< -o $@

$(BIN)/test_cards: tests/test_cards.c $(CARD_SRC) | $(BIN)
	$(CC) $(CFLAGS) $^ -o $@

$(BIN)/test_eval: tests/test_eval.c $(POKER_SRC) $(CARD_SRC) | $(BIN)
	$(CC) $(CFLAGS) $^ -o $@

test: $(BIN)/test_cards $(BIN)/test_eval
	@echo "== test_cards =="; ./$(BIN)/test_cards
	@echo "== test_eval  =="; ./$(BIN)/test_eval

run-demo: $(BIN)/poker
	./$(BIN)/poker data/hands_aakk.txt - 100000 5 12345

clean:
	rm -rf $(BIN)
