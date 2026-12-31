CC       = cc
CFLAGS   = -std=c11 -Wall -Wextra -Wpedantic -O2
CPPFLAGS = -Iinclude -Isrc -Isrc/lexer -MMD -MP
LDFLAGS  =

# make clean && make DEBUG=1
ifeq ($(DEBUG),1)
    CFLAGS  = -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -fno-omit-frame-pointer
    LDFLAGS = -fsanitize=address,undefined
endif

BUILD  = build
TARGET = $(BUILD)/compiler
LIB    = $(BUILD)/libcompiler.a

SRCS     = $(shell find src -name "*.c")
OBJS     = $(SRCS:%.c=$(BUILD)/%.o)
MAIN_OBJ = $(BUILD)/src/main.o

all: $(TARGET)

$(LIB): $(filter-out $(MAIN_OBJ),$(OBJS))
	@rm -f $@
	$(AR) rcs $@ $^

$(TARGET): $(MAIN_OBJ) $(LIB)
	$(CC) $(LDFLAGS) $^ -o $@

$(BUILD)/tests/test_parser: $(BUILD)/tests/parser/test_parser.o $(LIB)
	@mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) $^ -o $@

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

tests: $(BUILD)/tests/test_parser
	./$(BUILD)/tests/test_parser
	$(MAKE) -C tests/lexer test

clean:
	rm -rf $(BUILD)
	$(MAKE) -C tests/lexer clean

-include $(OBJS:.o=.d) $(BUILD)/tests/parser/test_parser.d

.PHONY: all run tests clean
