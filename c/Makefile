# Note: Required make file for building roms but not tests
#

HOST_ONLY_TARGETS := tests install-unity clean
ifeq ($(MAKECMDGOALS),)
    include $(N64_INST)/include/n64.mk
else ifneq ($(filter-out $(HOST_ONLY_TARGETS),$(MAKECMDGOALS)),)
    include $(N64_INST)/include/n64.mk
endif

# ==========================================
# Config 
# ==========================================

# Day C files 
DAYS := $(basename $(notdir $(wildcard src/day*.c)))
# C files that are not day like util
COMMON_SRCS := $(filter-out src/day%.c, $(wildcard src/*.c))
# Deployemnt path - As seen on the SummerCart
N64_DEPLOYMENT := /HOMEBREW/

N64_BUILD := build/n64
N64_CFLAGS += -Iinclude -std=gnu17 -Wall -Wextra -Wpedantic

ifeq ($(DEBUG), 1)
	N64_CFLAGS += -DAOC_DEBUG
endif

# --- Local Testing ---
HOST_CC := gcc
HOST_CFLAGS := -std=c17 -Wall -Wextra -Wpedantic -Iinclude -Itests/unity -DTEST -DAOC_DEBUG
HOST_BUILD := build/host
TEST_SRCS := $(wildcard tests/test_*.c)
TEST_BINS := $(patsubst tests/%.c,$(HOST_BUILD)/%,$(TEST_SRCS))

# --- Unity ---
UNITY_DIR := tests/unity
UNITY_URL := https://raw.githubusercontent.com/ThrowTheSwitch/Unity/master/src
UNITY_FILES := $(UNITY_DIR)/unity.c $(UNITY_DIR)/unity.h $(UNITY_DIR)/unity_internals.h

# --- Memory limiting ---
# Caping code at 1 MB less then max to leave room for libdragon.

# without Expansion Pak 
# 4 MB base RDRAM = 4194304 bytes
N64_RAM_LIMIT := 3145728

# with Expansion Pak 
# 8 MB base RDRAM = 8388608 bytes
# N64_RAM_LIMIT := 7340032 

.PHONY: all tests clean install-unity ram-check $(DAYS)

all: $(DAYS)

# ==========================================
# N64 MIPS Per-Day .z64 Targets
# ==========================================

.PRECIOUS: build/%.elf

$(DAYS): %: build/%.z64
	@mv -f $*.map build/ 2>/dev/null || true
	@$(MAKE) --no-print-directory ram-check ELF=build/$*.elf

build/%.z64: N64_ROM_TITLE = "AoC-26-$*"

$(N64_BUILD)/%.dfs: filesystem/%.txt | $(N64_BUILD)
	$(N64_MKDFS) $@ filesystem

$(DAYS:%=build/%.z64): build/%.z64: $(N64_BUILD)/%.dfs

$(DAYS:%=build/%.elf): build/%.elf: $(N64_BUILD)/main.o $(N64_BUILD)/%.o $(patsubst src/%.c,$(N64_BUILD)/%.o,$(COMMON_SRCS))

$(N64_BUILD)/main.o: n64/main.c | $(N64_BUILD)
	$(CC) $(N64_CFLAGS) -c $< -o $@

$(N64_BUILD)/%.o: src/%.c | $(N64_BUILD)
	$(CC) $(N64_CFLAGS) -c $< -o $@

$(N64_BUILD):
	mkdir -p $@

# RAM budget check 
# (.text + .data + .bss) >= $(N64_RAM_LIMIT)
# This has limits this just weight how much the build
# is not how much is been taking up when running
# ie Not a profiler.
ram-check:
	@ELFS="$(if $(ELF),$(ELF),$(wildcard build/*.elf))"; \
	if [ -z "$$ELFS" ]; then \
		echo "No .elf files found in build/. Run 'make day01' first."; \
		exit 1; \
	fi; \
	for elf in $$ELFS; do \
		mips64-elf-size $$elf | numfmt --header=1 --field=1-4 --to=iec-i --suffix=B --invalid=ignore | column -t; \
		TOTAL=$$(mips64-elf-size $$elf | awk 'NR==2 {print $$4}' ); \
		if [ "$$TOTAL" -gt "$(N64_RAM_LIMIT)" ]; then \
			echo "ERROR: $$elf uses $$TOTAL bytes (limit: $(N64_RAM_LIMIT))"; \
			exit 1; \
		fi; \
	done

# ==========================================
# Unit Tests 
# ==========================================
# --- Installing Unity ---
install-unity: $(UNITY_FILES)

$(UNITY_FILES): | $(UNITY_DIR)
	curl -fsSL $(UNITY_URL)/$(notdir $@) -o $@

$(UNITY_DIR):
	mkdir -p $@

# --- Run Unity --- 
tests: $(TEST_BINS)
	@for t in $(TEST_BINS); do ./$$t || exit 1; done

$(HOST_BUILD)/unity.o: $(UNITY_FILES) | $(HOST_BUILD)
	$(HOST_CC) $(HOST_CFLAGS) -c $(UNITY_DIR)/unity.c -o $@

$(HOST_BUILD)/test_%: tests/test_%.c src/%.c $(COMMON_SRCS) $(HOST_BUILD)/unity.o | $(HOST_BUILD)
	$(HOST_CC) $(HOST_CFLAGS) $^ -o $@

$(HOST_BUILD):
	mkdir -p $@

# ==========================================
# Utils
# ==========================================
# --- Clean ---
clean:
	rm -rf build
# --- Deploy to SummerCart ---
deploy-%: %
	@./scripts/deploy.sh ./build/$*.z64  "$(N64_DEPLOYMENT)"
