CC ?= cc
CPPFLAGS := -Iinclude
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic

BUILD_DIR := build
Q20_TEST := $(BUILD_DIR)/test_cleanroom_q20

.PHONY: test-q20

test-q20: $(Q20_TEST)
	$(Q20_TEST)

$(Q20_TEST): src/cleanroom_q20.c include/cleanroom_q20.h tests/host/test_cleanroom_q20.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/cleanroom_q20.c tests/host/test_cleanroom_q20.c -o $@

$(BUILD_DIR):
	mkdir -p $@
