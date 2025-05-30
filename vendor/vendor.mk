$(BUILD_DIR)/vendor/Unity/unity.o: $(SRC_DIR)/emulate/%.c
	mkdir -p $(shell dirname $@)
	$(CC) $(CFLAGS) -Isrc/emulate/include -c -o $@ $^

$(OUT_DIR)/emulate: $(VENDOR_OBJ) $(COMMON_OBJ)
	mkdir -p $(shell dirname $@)
	$(LD) $(LFLAGS) -o $@ $^

.PHONY: build_emu run_emu dbg_emu test_emu

build_emu: $(OUT_DIR)/emulate

run_emu: $(OUT_DIR)/emulate
	./$< $(ARGS)

dbg_emu: $(OUT_DIR)/emulate
	$(DBG) ./$< -- $(ARGS)


