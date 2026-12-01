#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "display.h"
#include "terminal.h"
#include "snake.h"
#include "utils.h"
#include "config.h"
#include "linked_list.h"

int main(void) {
	
	raw_on();
	atexit(raw_off);

	Screen *screen = init_screen(SCREEN_HEIGHT, SCREEN_WIDTH);
	Point snake_init_pos = {2, 2};
	Snake *snake = init_snake(screen, snake_init_pos);
	
	for (int i=0;i>-screen->width+1;i--) {
		Node *tail = snake->list->tail;
		Point pos = {tail->pos.y, wrap(tail->pos.x-1, screen->width)};
		Node *node = init_node(pos);
		append_node(snake->list, node);
	}

	for (;;) {
		usleep(200000);
		Key key = read_input();

		if (key == KEY_QUIT)
			break;
		
		if (update_snake(snake, key, screen->height, screen->width))
			break;		
		clear(screen, ' ');
		draw_snake(screen, snake);
		
		flip(screen, 1);
	}

	free_screen(screen);
	free_snake(snake);

	return 0;

}
