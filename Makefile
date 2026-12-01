CC ?= cc
PYTHON ?= python3
RISCV_CC ?= riscv64-unknown-elf-gcc
QEMU_RISCV32 ?= qemu-system-riscv32
CPPFLAGS := -Iinclude
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic
RISCV_CFLAGS := -std=c11 -Wall -Wextra -Werror -pedantic -march=rv32i -mabi=ilp32 -ffreestanding -fno-builtin -nostdlib -nostartfiles

BUILD_DIR := build
GENERATED_DIR := $(BUILD_DIR)/generated
SILU_LUT_HEADER := $(GENERATED_DIR)/silu_lut_q20.h
SOFTMAX_LUT_HEADER := $(GENERATED_DIR)/softmax_exp_lut_q20.h
Q20_TEST := $(BUILD_DIR)/test_cleanroom_q20
SYNTHETIC_MODEL_TEST := $(BUILD_DIR)/test_cleanroom_synthetic_model
STATIC_MODEL_VIEW_TEST := $(BUILD_DIR)/test_cleanroom_static_model_view
Q20_DENSE_PROJECTION_TEST := $(BUILD_DIR)/test_cleanroom_q20_dense_projection
Q20_RMSNORM_TEST := $(BUILD_DIR)/test_cleanroom_q20_rmsnorm
Q20_SILU_TEST := $(BUILD_DIR)/test_cleanroom_q20_silu
Q20_FFN_TEST := $(BUILD_DIR)/test_cleanroom_q20_ffn
Q20_SOFTMAX_TEST := $(BUILD_DIR)/test_cleanroom_q20_softmax
Q20_ATTENTION_TEST := $(BUILD_DIR)/test_cleanroom_q20_causal_attention
Q20_ROTARY_TEST := $(BUILD_DIR)/test_cleanroom_q20_rotary
KV_CACHE_TEST := $(BUILD_DIR)/test_cleanroom_kv_cache
QKV_ATTENTION_TEST := $(BUILD_DIR)/test_cleanroom_q20_qkv_attention
RESIDUAL_TEST := $(BUILD_DIR)/test_cleanroom_q20_residual
ATTENTION_BLOCK_TEST := $(BUILD_DIR)/test_cleanroom_q20_attention_block
FFN_BLOCK_TEST := $(BUILD_DIR)/test_cleanroom_q20_ffn_block
LAYER_TEST := $(BUILD_DIR)/test_cleanroom_q20_layer
EMBEDDING_TEST := $(BUILD_DIR)/test_cleanroom_q20_embedding
Q20_CLASSIFIER_TEST := $(BUILD_DIR)/test_cleanroom_q20_classifier
SYNTHETIC_RUNNER_TEST := $(BUILD_DIR)/test_cleanroom_synthetic_runner
RV32_Q20_TEST := $(BUILD_DIR)/test_cleanroom_q20_rv32.elf
RV32_Q20_DENSE_PROJECTION_TEST := $(BUILD_DIR)/test_cleanroom_q20_dense_projection_rv32.elf
RV32_SYNTHETIC_MODEL_TEST := $(BUILD_DIR)/test_cleanroom_synthetic_model_rv32.elf
RV32_LAYER_TEST := $(BUILD_DIR)/test_cleanroom_q20_layer_rv32.elf
RV32_SYNTHETIC_RUNNER_TEST := $(BUILD_DIR)/test_cleanroom_synthetic_runner_rv32.elf

.PHONY: generate-silu-lut generate-softmax-lut test-q20 test-synthetic-model test-static-model-view test-q20-dense-projection test-q20-rmsnorm test-q20-silu test-q20-ffn test-q20-softmax test-q20-causal-attention test-q20-rotary test-kv-cache test-q20-qkv-attention test-q20-residual test-q20-attention-block test-q20-ffn-block test-q20-layer test-q20-embedding test-q20-classifier test-synthetic-runner test-q20-rv32 test-q20-dense-projection-rv32 test-synthetic-model-rv32 test-q20-layer-rv32 test-synthetic-runner-rv32

generate-silu-lut: $(SILU_LUT_HEADER)
generate-softmax-lut: $(SOFTMAX_LUT_HEADER)

test-q20: $(Q20_TEST)
	$(Q20_TEST)

test-synthetic-model: $(SYNTHETIC_MODEL_TEST)
	$(SYNTHETIC_MODEL_TEST)

test-static-model-view: $(STATIC_MODEL_VIEW_TEST)
	$(STATIC_MODEL_VIEW_TEST)

test-q20-dense-projection: $(Q20_DENSE_PROJECTION_TEST)
	$(Q20_DENSE_PROJECTION_TEST)

test-q20-rmsnorm: $(Q20_RMSNORM_TEST)
	$(Q20_RMSNORM_TEST)

test-q20-silu: $(Q20_SILU_TEST)
	$(Q20_SILU_TEST)

test-q20-ffn: $(Q20_FFN_TEST)
	$(Q20_FFN_TEST)

test-q20-softmax: $(Q20_SOFTMAX_TEST)
	$(Q20_SOFTMAX_TEST)

test-q20-causal-attention: $(Q20_ATTENTION_TEST)
	$(Q20_ATTENTION_TEST)

test-q20-rotary: $(Q20_ROTARY_TEST)
	$(Q20_ROTARY_TEST)

test-kv-cache: $(KV_CACHE_TEST)
	$(KV_CACHE_TEST)

test-q20-qkv-attention: $(QKV_ATTENTION_TEST)
	$(QKV_ATTENTION_TEST)

test-q20-residual: $(RESIDUAL_TEST)
	$(RESIDUAL_TEST)

test-q20-attention-block: $(ATTENTION_BLOCK_TEST)
	$(ATTENTION_BLOCK_TEST)

test-q20-ffn-block: $(FFN_BLOCK_TEST)
	$(FFN_BLOCK_TEST)

test-q20-layer: $(LAYER_TEST)
	$(LAYER_TEST)

test-q20-embedding: $(EMBEDDING_TEST)
	$(EMBEDDING_TEST)

test-q20-classifier: $(Q20_CLASSIFIER_TEST)
	$(Q20_CLASSIFIER_TEST)

test-synthetic-runner: $(SYNTHETIC_RUNNER_TEST)
	$(SYNTHETIC_RUNNER_TEST)

test-q20-rv32: $(RV32_Q20_TEST)
	$(QEMU_RISCV32) -machine virt -nographic -bios none -kernel $(RV32_Q20_TEST)

test-q20-dense-projection-rv32: $(RV32_Q20_DENSE_PROJECTION_TEST)
	$(QEMU_RISCV32) -machine virt -nographic -bios none -kernel $(RV32_Q20_DENSE_PROJECTION_TEST)

test-synthetic-model-rv32: $(RV32_SYNTHETIC_MODEL_TEST)
	$(QEMU_RISCV32) -machine virt -nographic -bios none -kernel $(RV32_SYNTHETIC_MODEL_TEST)

test-q20-layer-rv32: $(RV32_LAYER_TEST)
	$(QEMU_RISCV32) -machine virt -nographic -bios none -kernel $(RV32_LAYER_TEST)

test-synthetic-runner-rv32: $(RV32_SYNTHETIC_RUNNER_TEST)
	$(QEMU_RISCV32) -machine virt -nographic -bios none -kernel $(RV32_SYNTHETIC_RUNNER_TEST)

$(Q20_TEST): src/cleanroom_q20.c include/cleanroom_q20.h tests/host/test_cleanroom_q20.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/cleanroom_q20.c tests/host/test_cleanroom_q20.c -o $@

$(SYNTHETIC_MODEL_TEST): src/cleanroom_synthetic_model.c include/cleanroom_synthetic_model.h tests/host/test_cleanroom_synthetic_model.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/cleanroom_synthetic_model.c tests/host/test_cleanroom_synthetic_model.c -o $@

$(STATIC_MODEL_VIEW_TEST): src/cleanroom_static_model_view.c include/cleanroom_static_model_view.h tests/host/test_cleanroom_static_model_view.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/cleanroom_static_model_view.c tests/host/test_cleanroom_static_model_view.c -o $@

$(Q20_DENSE_PROJECTION_TEST): src/cleanroom_q20_dense_projection.c include/cleanroom_q20_dense_projection.h include/cleanroom_static_model_view.h tests/host/test_cleanroom_q20_dense_projection.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/cleanroom_q20_dense_projection.c tests/host/test_cleanroom_q20_dense_projection.c -o $@

$(Q20_RMSNORM_TEST): src/cleanroom_q20_rmsnorm.c include/cleanroom_q20_rmsnorm.h include/cleanroom_static_model_view.h tests/host/test_cleanroom_q20_rmsnorm.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/cleanroom_q20_rmsnorm.c tests/host/test_cleanroom_q20_rmsnorm.c -o $@

$(Q20_SILU_TEST): src/cleanroom_q20_silu.c include/cleanroom_q20_silu.h tests/host/test_cleanroom_q20_silu.c $(SILU_LUT_HEADER) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) -I$(GENERATED_DIR) $(CFLAGS) src/cleanroom_q20_silu.c tests/host/test_cleanroom_q20_silu.c -o $@

$(Q20_FFN_TEST): src/cleanroom_q20_ffn.c include/cleanroom_q20_ffn.h src/cleanroom_q20_dense_projection.c include/cleanroom_q20_dense_projection.h src/cleanroom_q20_silu.c include/cleanroom_q20_silu.h tests/host/test_cleanroom_q20_ffn.c $(SILU_LUT_HEADER) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) -I$(GENERATED_DIR) $(CFLAGS) src/cleanroom_q20_dense_projection.c src/cleanroom_q20_silu.c src/cleanroom_q20_ffn.c tests/host/test_cleanroom_q20_ffn.c -o $@

$(Q20_SOFTMAX_TEST): src/cleanroom_q20_softmax.c include/cleanroom_q20_softmax.h tests/host/test_cleanroom_q20_softmax.c $(SOFTMAX_LUT_HEADER) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) -I$(GENERATED_DIR) $(CFLAGS) src/cleanroom_q20_softmax.c tests/host/test_cleanroom_q20_softmax.c -o $@

$(EMBEDDING_TEST): src/cleanroom_q20_embedding.c include/cleanroom_q20_embedding.h tests/host/test_cleanroom_q20_embedding.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/cleanroom_q20_embedding.c tests/host/test_cleanroom_q20_embedding.c -o $@

$(Q20_CLASSIFIER_TEST): src/cleanroom_q20_classifier.c include/cleanroom_q20_classifier.h src/cleanroom_q20_dense_projection.c tests/host/test_cleanroom_q20_classifier.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/cleanroom_q20_dense_projection.c src/cleanroom_q20_classifier.c tests/host/test_cleanroom_q20_classifier.c -o $@

$(SYNTHETIC_RUNNER_TEST): tests/host/test_cleanroom_synthetic_runner.c $(SILU_LUT_HEADER) $(SOFTMAX_LUT_HEADER) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) -I$(GENERATED_DIR) $(CFLAGS) src/cleanroom_kv_cache.c src/cleanroom_q20_softmax.c src/cleanroom_q20_causal_attention.c src/cleanroom_q20_dense_projection.c src/cleanroom_q20_qkv_attention.c src/cleanroom_q20_residual.c src/cleanroom_q20_attention_block.c src/cleanroom_q20_silu.c src/cleanroom_q20_ffn.c src/cleanroom_q20_rmsnorm.c src/cleanroom_q20_ffn_block.c src/cleanroom_q20_layer.c src/cleanroom_q20_embedding.c src/cleanroom_q20_classifier.c src/cleanroom_synthetic_runner.c tests/host/test_cleanroom_synthetic_runner.c -o $@

$(LAYER_TEST): src/cleanroom_q20_layer.c include/cleanroom_q20_layer.h tests/host/test_cleanroom_q20_layer.c $(SILU_LUT_HEADER) $(SOFTMAX_LUT_HEADER) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) -I$(GENERATED_DIR) $(CFLAGS) src/cleanroom_kv_cache.c src/cleanroom_q20_softmax.c src/cleanroom_q20_causal_attention.c src/cleanroom_q20_dense_projection.c src/cleanroom_q20_qkv_attention.c src/cleanroom_q20_residual.c src/cleanroom_q20_attention_block.c src/cleanroom_q20_silu.c src/cleanroom_q20_ffn.c src/cleanroom_q20_rmsnorm.c src/cleanroom_q20_ffn_block.c src/cleanroom_q20_layer.c tests/host/test_cleanroom_q20_layer.c -o $@

$(FFN_BLOCK_TEST): src/cleanroom_q20_ffn_block.c include/cleanroom_q20_ffn_block.h src/cleanroom_q20_ffn.c src/cleanroom_q20_rmsnorm.c tests/host/test_cleanroom_q20_ffn_block.c $(SILU_LUT_HEADER) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) -I$(GENERATED_DIR) $(CFLAGS) src/cleanroom_q20_dense_projection.c src/cleanroom_q20_silu.c src/cleanroom_q20_ffn.c src/cleanroom_q20_rmsnorm.c src/cleanroom_q20_ffn_block.c tests/host/test_cleanroom_q20_ffn_block.c -o $@

$(ATTENTION_BLOCK_TEST): src/cleanroom_q20_attention_block.c include/cleanroom_q20_attention_block.h src/cleanroom_q20_qkv_attention.c src/cleanroom_q20_residual.c tests/host/test_cleanroom_q20_attention_block.c $(SOFTMAX_LUT_HEADER) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) -I$(GENERATED_DIR) $(CFLAGS) src/cleanroom_kv_cache.c src/cleanroom_q20_softmax.c src/cleanroom_q20_causal_attention.c src/cleanroom_q20_dense_projection.c src/cleanroom_q20_qkv_attention.c src/cleanroom_q20_residual.c src/cleanroom_q20_attention_block.c tests/host/test_cleanroom_q20_attention_block.c -o $@

$(RESIDUAL_TEST): src/cleanroom_q20_residual.c include/cleanroom_q20_residual.h src/cleanroom_q20_dense_projection.c tests/host/test_cleanroom_q20_residual.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/cleanroom_q20_dense_projection.c src/cleanroom_q20_residual.c tests/host/test_cleanroom_q20_residual.c -o $@

$(QKV_ATTENTION_TEST): src/cleanroom_q20_qkv_attention.c include/cleanroom_q20_qkv_attention.h src/cleanroom_q20_dense_projection.c src/cleanroom_q20_causal_attention.c src/cleanroom_q20_softmax.c src/cleanroom_kv_cache.c tests/host/test_cleanroom_q20_qkv_attention.c $(SOFTMAX_LUT_HEADER) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) -I$(GENERATED_DIR) $(CFLAGS) src/cleanroom_kv_cache.c src/cleanroom_q20_softmax.c src/cleanroom_q20_causal_attention.c src/cleanroom_q20_dense_projection.c src/cleanroom_q20_qkv_attention.c tests/host/test_cleanroom_q20_qkv_attention.c -o $@

$(KV_CACHE_TEST): src/cleanroom_kv_cache.c include/cleanroom_kv_cache.h tests/host/test_cleanroom_kv_cache.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/cleanroom_kv_cache.c tests/host/test_cleanroom_kv_cache.c -o $@

$(Q20_ROTARY_TEST): src/cleanroom_q20_rotary.c include/cleanroom_q20_rotary.h tests/host/test_cleanroom_q20_rotary.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/cleanroom_q20_rotary.c tests/host/test_cleanroom_q20_rotary.c -o $@

$(Q20_ATTENTION_TEST): src/cleanroom_q20_causal_attention.c include/cleanroom_q20_causal_attention.h src/cleanroom_q20_softmax.c include/cleanroom_q20_softmax.h tests/host/test_cleanroom_q20_causal_attention.c $(SOFTMAX_LUT_HEADER) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) -I$(GENERATED_DIR) $(CFLAGS) src/cleanroom_kv_cache.c src/cleanroom_q20_softmax.c src/cleanroom_q20_causal_attention.c tests/host/test_cleanroom_q20_causal_attention.c -o $@

$(SOFTMAX_LUT_HEADER): scripts/generate-softmax-exp-lut-q20.py | $(GENERATED_DIR)
	$(PYTHON) scripts/generate-softmax-exp-lut-q20.py --output $@

$(SILU_LUT_HEADER): scripts/generate-silu-lut-q20.py | $(GENERATED_DIR)
	$(PYTHON) scripts/generate-silu-lut-q20.py --output $@

$(GENERATED_DIR):
	mkdir -p $@

$(RV32_Q20_TEST): src/cleanroom_q20.c include/cleanroom_q20.h tests/rv32/start.S tests/rv32/linker.ld tests/rv32/test_cleanroom_q20.c | $(BUILD_DIR)
	$(RISCV_CC) $(CPPFLAGS) $(RISCV_CFLAGS) -Wl,-T,tests/rv32/linker.ld -Wl,--gc-sections tests/rv32/start.S src/cleanroom_q20.c tests/rv32/test_cleanroom_q20.c -lgcc -o $@

$(RV32_Q20_DENSE_PROJECTION_TEST): src/cleanroom_q20_dense_projection.c include/cleanroom_q20_dense_projection.h include/cleanroom_static_model_view.h tests/rv32/start.S tests/rv32/linker.ld tests/rv32/test_cleanroom_q20_dense_projection.c | $(BUILD_DIR)
	$(RISCV_CC) $(CPPFLAGS) $(RISCV_CFLAGS) -Wl,-T,tests/rv32/linker.ld -Wl,--gc-sections tests/rv32/start.S src/cleanroom_q20_dense_projection.c tests/rv32/test_cleanroom_q20_dense_projection.c -lgcc -o $@

$(RV32_LAYER_TEST): tests/rv32/start.S tests/rv32/linker.ld tests/rv32/test_cleanroom_q20_layer.c $(SILU_LUT_HEADER) $(SOFTMAX_LUT_HEADER) | $(BUILD_DIR)
	$(RISCV_CC) $(CPPFLAGS) -I$(GENERATED_DIR) $(RISCV_CFLAGS) -Wl,-T,tests/rv32/linker.ld -Wl,--gc-sections tests/rv32/start.S src/cleanroom_kv_cache.c src/cleanroom_q20_softmax.c src/cleanroom_q20_causal_attention.c src/cleanroom_q20_dense_projection.c src/cleanroom_q20_qkv_attention.c src/cleanroom_q20_residual.c src/cleanroom_q20_attention_block.c src/cleanroom_q20_silu.c src/cleanroom_q20_ffn.c src/cleanroom_q20_rmsnorm.c src/cleanroom_q20_ffn_block.c src/cleanroom_q20_layer.c tests/rv32/test_cleanroom_q20_layer.c -lgcc -o $@

$(RV32_SYNTHETIC_RUNNER_TEST): tests/rv32/start.S tests/rv32/linker.ld tests/rv32/test_cleanroom_synthetic_runner.c $(SILU_LUT_HEADER) $(SOFTMAX_LUT_HEADER) | $(BUILD_DIR)
	$(RISCV_CC) $(CPPFLAGS) -I$(GENERATED_DIR) $(RISCV_CFLAGS) -Wl,-T,tests/rv32/linker.ld -Wl,--gc-sections tests/rv32/start.S src/cleanroom_kv_cache.c src/cleanroom_q20_softmax.c src/cleanroom_q20_causal_attention.c src/cleanroom_q20_dense_projection.c src/cleanroom_q20_qkv_attention.c src/cleanroom_q20_residual.c src/cleanroom_q20_attention_block.c src/cleanroom_q20_silu.c src/cleanroom_q20_ffn.c src/cleanroom_q20_rmsnorm.c src/cleanroom_q20_ffn_block.c src/cleanroom_q20_layer.c src/cleanroom_q20_embedding.c src/cleanroom_q20_classifier.c src/cleanroom_synthetic_runner.c tests/rv32/test_cleanroom_synthetic_runner.c -lgcc -o $@

$(RV32_SYNTHETIC_MODEL_TEST): src/cleanroom_synthetic_model.c include/cleanroom_synthetic_model.h tests/rv32/start.S tests/rv32/linker.ld tests/rv32/test_cleanroom_synthetic_model.c | $(BUILD_DIR)
	$(RISCV_CC) $(CPPFLAGS) $(RISCV_CFLAGS) -Wl,-T,tests/rv32/linker.ld -Wl,--gc-sections tests/rv32/start.S src/cleanroom_synthetic_model.c tests/rv32/test_cleanroom_synthetic_model.c -lgcc -o $@

$(BUILD_DIR):
	mkdir -p $@
