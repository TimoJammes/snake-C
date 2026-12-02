#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#include "display.h"
#include "terminal.h"
#include "snake.h"
#include "utils.h"
#include "config.h"
#include "linked_list.h"
#include "point.h"
#include "apple.h"

static const double dt = (double) 1 / FPS;

int main(void) {
	srand(time(NULL));
	
	raw_terminal_setup();	

	Screen *screen = init_screen(SCREEN_HEIGHT, SCREEN_WIDTH);

	Point snake_init_pos = {2, 2};
	Snake *snake = init_snake(screen, snake_init_pos);
	Point dir = {0, -1};
	snake_add_length(snake, screen, dir, 3);
	
	Apple *apple = NULL;
	regen_apple(screen, snake, &apple);
	
	double last_time = now_sec();
	
//	Key key = KEY_NONE;

	for (;;) {
		Key key = read_input();
	
		if (key == KEY_QUIT)
			break;			
		
		if (snake_usable_key(snake, key))
	//		key = potential_key;
			update_snake_dir(snake, key);
		
		if (now_sec() - last_time < dt) {
			usleep(1000);			
			continue;
		}

	//	if (is_arrow_key(key))
	//		update_snake_dir(snake, key);
		
		if (update_snake_pos(snake, screen->height, screen->width))
			break;		
		
		if (point_eq(apple->pos, snake->list->head->pos)) {
			snake_add_length(snake, screen, snake_tail_dir(snake), 1);
			regen_apple(screen, snake, &apple);
		}
					
		
		clear(screen, ' ');
		draw_snake(screen, snake);
		draw_apple(screen, apple);
		
		flip(screen, 1, snake->list->length);
		
		last_time += dt;

		double now = now_sec();

		if (now - last_time > 2 * dt)
			last_time = now;

		//key = KEY_NONE;
	}

	free_screen(screen);
	free_snake(snake);
	free_apple(apple);
	return 0;

}
