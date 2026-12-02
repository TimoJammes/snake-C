#include <stdio.h>
//#include <stdlib.h>
#include <unistd.h>

#include "display.h"
#include "terminal.h"
#include "snake.h"
#include "utils.h"
#include "config.h"
#include "linked_list.h"

int main(void) {
	
	raw_terminal_setup();	

	Screen *screen = init_screen(SCREEN_HEIGHT, SCREEN_WIDTH);
	Point snake_init_pos = {2, 2};
	Snake *snake = init_snake(screen, snake_init_pos);
	
	snake_add_length(snake, screen, 0, -1, 4);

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
