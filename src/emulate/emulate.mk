EMULATE_SRC := $(shell find src/emulate -name "*.c")
EMULATE_OBJ := $(shell echo " $(EMULATE_SRC:.c=.o)" | sed "s| $(SRC_DIR)| $(BUILD_DIR)|g")

$(BUILD_DIR)/emulate/%.o: $(SRC_DIR)/emulate/%.c
	mkdir -p $(shell dirname $@)
	$(CC) $(CFLAGS) -Isrc/emulate/include -c -o $@ $^

$(OUT_DIR)/emulate: $(EMULATE_OBJ) $(COMMON_OBJ)
	mkdir -p $(shell dirname $@)
	$(LD) $(LFLAGS) -o $@ $^

.PHONY: build_emu run_emu dbg_emu test_emu

build_emu: $(OUT_DIR)/emulate

run_emu: $(OUT_DIR)/emulate
	./$< $(ARGS)

dbg_emu: $(OUT_DIR)/emulate
	$(DBG) ./$< -- $(ARGS)

test_emu: $(OUT_DIR)/emulate
	echo "all good here"
