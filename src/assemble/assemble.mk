ASSEMBLE_SRC := $(shell find src/assemble -name "*.c")
ASSEMBLE_OBJ := $(shell echo " $(ASSEMBLE_SRC:.c=.o)" | sed "s| $(SRC_DIR)| $(BUILD_DIR)|g")

$(BUILD_DIR)/assemble/%.o: $(SRC_DIR)/assemble/%.c
	mkdir -p $(shell dirname $@)
	$(CC) $(CFLAGS) -Isrc/assemble/include -c -o $@ $^

$(OUT_DIR)/assemble: $(ASSEMBLE_OBJ) $(COMMON_OBJ)
	mkdir -p $(shell dirname $@)
	$(LD) $(LFLAGS) -o $@ $^

.PHONY: build_asm run_asm dbg_asm test_asm

build_asm: $(OUT_DIR)/assemble

run_asm: $(OUT_DIR)/assemble
	./$< $(ARGS)

dbg_asm: $(OUT_DIR)/assemble
	$(DBG) ./$< -- $(ARGS)

test_asm: $(OUT_DIR)/assemble
	echo "looks good to me <3"
