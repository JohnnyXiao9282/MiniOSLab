CC      := gcc
CFLAGS  := -std=c17 -Wall -Wextra -Wpedantic -g -pthread -I.
BUILD   := build

ALLOC_SRC  := $(wildcard allocator/*.c)
POOL_SRC   := $(wildcard threadpool/*.c)
SCHED_SRC  := $(wildcard scheduler/*.c)
LIB_SRC    := $(ALLOC_SRC) $(POOL_SRC) $(SCHED_SRC)
LIB_OBJ    := $(LIB_SRC:%.c=$(BUILD)/%.o)

TEST_SRC   := $(wildcard tests/*.c)
TEST_BIN   := $(TEST_SRC:tests/%.c=$(BUILD)/tests/%)

.PHONY: all test clean

all: $(LIB_OBJ)

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/tests/%: tests/%.c $(LIB_OBJ)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< $(LIB_OBJ) -o $@

test: $(TEST_BIN)
	@for t in $(TEST_BIN); do echo "== $$t"; ./$$t || exit 1; done

clean:
	rm -rf $(BUILD)
