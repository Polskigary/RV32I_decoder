CC      = clang
CFLAGS  = -O0 -g -Wall -Wextra -Wpedantic -Wshadow -fsanitize=address,undefined
LDFLAGS = -fsanitize=address,undefined

SRC_DIR   = src
OBJ_DIR   = obj
BUILD_DIR = build
INC_DIR   = include
TARGET    = $(BUILD_DIR)/program

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))
DEPS = $(OBJS:.o=.d)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -I$(INC_DIR) -MMD -MP -c $< -o $@

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)

-include $(DEPS)
