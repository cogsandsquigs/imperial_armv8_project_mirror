EMU_TEST_SRC := $(shell find $(TEST_DIR)/emulate -name "*.c")
EMU_TEST_OUTS := $(shell echo " $(EMU_TEST_SRC:.c=.elf)" | sed "s| $(TEST_DIR)| $(TESTERS_DIR)|g")
EMU_TEST_TXTS := $(shell echo " $(EMU_TEST_SRC:.c=.txt)" | sed "s| $(TEST_DIR)| $(RESULTS_DIR)|g")

EMULATE_MAINLESS_OBJ := $(shell echo $(EMULATE_OBJ) | sed "s/ /\n/g" | grep -v emulate.o)

.PHONY: emu_testers

emu_testers: $(EMU_TEST_OUTS)

$(TESTERS_DIR)/emulate/%.elf: $(TEST_DIR)/emulate/%.c $(EMULATE_MAINLESS_OBJ)
	mkdir -p $(shell dirname $@)
	$(CC) $(TESTCFLAGS) -I$(SRC_DIR)/emulate/include -o $@ $^ $(LINK_LIBUNITY)
