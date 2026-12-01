CC ?= cc
RISCV_CC ?= riscv64-unknown-elf-gcc
QEMU_RISCV32 ?= qemu-system-riscv32
CPPFLAGS := -Iinclude
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic
RISCV_CFLAGS := -std=c11 -Wall -Wextra -Werror -pedantic -march=rv32i -mabi=ilp32 -ffreestanding -fno-builtin -nostdlib -nostartfiles

BUILD_DIR := build
Q20_TEST := $(BUILD_DIR)/test_cleanroom_q20
SYNTHETIC_MODEL_TEST := $(BUILD_DIR)/test_cleanroom_synthetic_model
RV32_Q20_TEST := $(BUILD_DIR)/test_cleanroom_q20_rv32.elf
RV32_SYNTHETIC_MODEL_TEST := $(BUILD_DIR)/test_cleanroom_synthetic_model_rv32.elf

.PHONY: test-q20 test-synthetic-model test-q20-rv32 test-synthetic-model-rv32

test-q20: $(Q20_TEST)
	$(Q20_TEST)

test-synthetic-model: $(SYNTHETIC_MODEL_TEST)
	$(SYNTHETIC_MODEL_TEST)

test-q20-rv32: $(RV32_Q20_TEST)
	$(QEMU_RISCV32) -machine virt -nographic -bios none -kernel $(RV32_Q20_TEST)

test-synthetic-model-rv32: $(RV32_SYNTHETIC_MODEL_TEST)
	$(QEMU_RISCV32) -machine virt -nographic -bios none -kernel $(RV32_SYNTHETIC_MODEL_TEST)

$(Q20_TEST): src/cleanroom_q20.c include/cleanroom_q20.h tests/host/test_cleanroom_q20.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/cleanroom_q20.c tests/host/test_cleanroom_q20.c -o $@

$(SYNTHETIC_MODEL_TEST): src/cleanroom_synthetic_model.c include/cleanroom_synthetic_model.h tests/host/test_cleanroom_synthetic_model.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/cleanroom_synthetic_model.c tests/host/test_cleanroom_synthetic_model.c -o $@

$(RV32_Q20_TEST): src/cleanroom_q20.c include/cleanroom_q20.h tests/rv32/start.S tests/rv32/linker.ld tests/rv32/test_cleanroom_q20.c | $(BUILD_DIR)
	$(RISCV_CC) $(CPPFLAGS) $(RISCV_CFLAGS) -Wl,-T,tests/rv32/linker.ld -Wl,--gc-sections tests/rv32/start.S src/cleanroom_q20.c tests/rv32/test_cleanroom_q20.c -lgcc -o $@

$(RV32_SYNTHETIC_MODEL_TEST): src/cleanroom_synthetic_model.c include/cleanroom_synthetic_model.h tests/rv32/start.S tests/rv32/linker.ld tests/rv32/test_cleanroom_synthetic_model.c | $(BUILD_DIR)
	$(RISCV_CC) $(CPPFLAGS) $(RISCV_CFLAGS) -Wl,-T,tests/rv32/linker.ld -Wl,--gc-sections tests/rv32/start.S src/cleanroom_synthetic_model.c tests/rv32/test_cleanroom_synthetic_model.c -lgcc -o $@

$(BUILD_DIR):
	mkdir -p $@
