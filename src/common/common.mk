COMMON_SRC := $(shell find src/common -name "*.c")
COMMON_OBJ := $(shell echo " $(COMMON_OBJ:.c=.o)" | sed "s| $(SRC_DIR)| $(BUILD_DIR)|g")

$(BUILD_DIR)/common/%.o: $(SRC_DIR)/common/%.c
	mkdir -p $(shell dirname $@)
	$(CC) $(CFLAGS) -c -o $@ $^

