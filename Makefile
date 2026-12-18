CC = gcc
CFLAGS = -Iinclude -Wall -g

SRC = src
INC = include
BIN = bin
BUILD = build
EXAMPLES = examples

LIB_SRCS = $(SRC)/arena.c $(SRC)/layers.c $(SRC)/tensor.c
LIB_OBJS = $(patsubst $(SRC)/%.c, $(BUILD)/%.o, $(LIB_SRCS))

EXAMPLE_SRCS = $(EXAMPLES)/forward_pass.c $(EXAMPLES)/tensor_demo.c $(EXAMPLES)/testing.c
EXAMPLE_BINS = $(EXAMPLE_SRCS:$(EXAMPLES)/%.c=$(BIN)/%)

.PHONY: all clean

all: $(BIN) $(BUILD) $(EXAMPLE_BINS)

$(BIN):
	mkdir -p $(BIN)

$(BUILD):
	mkdir -p $(BUILD)

$(BIN)/%: $(EXAMPLES)/%.c $(LIB_OBJS)
	$(CC) $(CFLAGS) -o $@ $< $(LIB_OBJS)

$(BUILD)/%.o: $(SRC)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BIN) $(BUILD)