CC = gcc
CFLAGS = -Wall -Wextra -MMD -MP
SRCDIR = project
BUILD = build
SRCS = main.c display.c snake.c linked_list.c terminal.c utils.c point.c apple.c
OBJS = $(SRCS:%.c=$(BUILD)/%.o)

snake: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

$(BUILD)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

-include $(OBJS:.o=.d)

.PHONY: debug clean
debug: CFLAGS += -g -fsanitize=address -O0 -fsanitize=address,undefined -fno-omit-frame-pointer
debug: clean snake

clean:
	rm -rf $(BUILD) snake
