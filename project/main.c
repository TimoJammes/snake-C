#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "display.h"
#include "terminal.h"
#include "snake.h"
#include "utils.h"

#define HEIGHT 10
#define WIDTH 20
int main(void) {
	
	raw_on();
	atexit(raw_off);

	Screen *screen = init_screen(HEIGHT, WIDTH);
	Snake *snake = init_snake(2, 2);
	
	for (int i=0;i>-10;i--) {
		Node *tail = snake->list->tail;
		Point pos = {tail->pos.y, wrap(tail->pos.x-1, WIDTH)};
		Node *node = init_node(pos);
		append_node(snake->list, node);
	}

	for (;;) {
		usleep(200000);
		Key key = read_input();

		if (key == KEY_QUIT)
			break;
		
		//if (is_arrow_key(key)) {
		update_snake(snake, key, screen->height, screen->width);	
		//}
		
		clear(screen, ' ');
		draw_snake(screen, snake);
		
		flip(screen, 1);
	}

	free_screen(screen);
	free_snake(snake);

	return 0;

}
