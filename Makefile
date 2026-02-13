APP      := server
CC       := clang
BUILD    := debug

# Standard & Includes
STD      := -std=c23 -D_POSIX_C_SOURCE=200809L -D_GNU_SOURCE
INC      := -Iinclude -Isrc -Ilib/log/src -Ilib/unity/src

# Paranoid Warnings (Applied to YOUR code)
WARN     := -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wstrict-prototypes

# --- Gperf Settings ---
GPERF_SRC   := $(wildcard src/gperf/*.gperf)
GPERF_GEN   := $(patsubst src/gperf/%.gperf, src/%.c, $(GPERF_SRC))
GPERF_FLAGS := -t --ignore-case 

# Build Modes
ifeq ($(BUILD),debug)
    CFLAGS  := $(STD) $(WARN) $(INC) -g3 -O0 -DDEBUG -fsanitize=address,undefined
    LDFLAGS := -fsanitize=address,undefined
    OUT     := build/debug
else
    CFLAGS  := $(STD) $(WARN) $(INC) -O3 -g3 -fsanitize=address,undefined -DNDEBUG -D_FORTIFY_SOURCE=2 -fstack-protector-strong -fPIE
    LDFLAGS := -pie -Wl,-z,relro,-z,now -s -fsanitize=address,undefined
    OUT     := build/release
endif

# --- Sources ---
LOG_SRC  := lib/log/src/log.c
LOG_OBJ  := $(LOG_SRC:%.c=$(OUT)/%.o)

UNITY_SRC:= lib/unity/src/unity.c
UNITY_OBJ:= $(UNITY_SRC:%.c=$(OUT)/%.o)

EXISTING_SRC := $(wildcard src/*.c)
CORE_SRC_RAW := $(filter-out src/main.c $(GPERF_GEN), $(EXISTING_SRC))

CORE_SRC     := $(CORE_SRC_RAW) $(GPERF_GEN)
CORE_OBJ     := $(CORE_SRC:%.c=$(OUT)/%.o)

GPERF_OBJ    := $(GPERF_GEN:%.c=$(OUT)/%.o)
$(GPERF_OBJ): CFLAGS += -Wno-conversion -Wno-sign-conversion -Wno-unused-parameter

MAIN_SRC := src/main.c
MAIN_OBJ := $(MAIN_SRC:%.c=$(OUT)/%.o)

TEST_SRC := $(wildcard tests/*/*.c)
TEST_BIN := $(TEST_SRC:%.c=$(OUT)/%.bin)

DEPS     := $(LOG_OBJ:.o=.d) $(UNITY_OBJ:.o=.d) $(CORE_OBJ:.o=.d) $(MAIN_OBJ:.o=.d) $(TEST_BIN:.bin=.d)

.PHONY: all clean test db

all: $(OUT)/$(APP)

# Main App Link
$(OUT)/$(APP): $(LOG_OBJ) $(CORE_OBJ) $(MAIN_OBJ)
	@mkdir -p $(@D)
	@echo "  [LD] $@"
	@$(CC) $^ -o $@ $(LDFLAGS)

# Test Binary Link
$(OUT)/%.bin: %.c $(CORE_OBJ) $(LOG_OBJ) $(UNITY_OBJ)
	@mkdir -p $(@D)
	@echo "  [LD] $@"
	@$(CC) $(CFLAGS) $< $(CORE_OBJ) $(LOG_OBJ) $(UNITY_OBJ) -o $@ $(LDFLAGS)

src/%.c: src/gperf/%.gperf
	@echo "  [GPERF] $< -> $@"
	@gperf $(GPERF_FLAGS) --lookup-function-name=$(basename $(notdir $<))_lookup --output-file=$@ $<

# Compile Rule
$(OUT)/%.o: %.c
	@mkdir -p $(@D)
	@echo "  [CC] $<"
	@$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

test: $(TEST_BIN)
	@for t in $(TEST_BIN); do echo "Running $$t"; ./$$t || exit 1; done

clean:
	@rm -rf build
	@rm -f $(GPERF_GEN)

db: clean
	@echo "  [BEAR] Generating compile_commands.json..."
	@bear -- $(MAKE) all
	@echo "  [BEAR] Done."

-include $(DEPS)
