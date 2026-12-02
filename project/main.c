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

static double now_sec(void) {
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	
	return ts.tv_sec + ts.tv_nsec / 1e9;
}

int main(void) {
	srand(42); //init rand(), same seed = reproducible
	
	raw_terminal_setup();	

	Screen *screen = init_screen(SCREEN_HEIGHT, SCREEN_WIDTH);

	Point snake_init_pos = {2, 2};
	Snake *snake = init_snake(screen, snake_init_pos);
	snake_add_length(snake, screen, 0, -1, 3);
	
	Apple *apple = NULL;
	regen_apple(screen, snake, &apple);
	
	double next = now_sec();

	for (;;) {
//		usleep(200000);
		Key key = read_input();
		
		if (key == KEY_QUIT)
			break;
		
		if (is_arrow_key(key))
			update_snake_dir(snake, key);
		
		if (update_snake_pos(snake, screen->height, screen->width))
			break;		
		
		if (point_eq(apple->pos, snake->list->head->pos)) {
			snake_add_length(snake, screen, snake->dir_y, snake->dir_x, 1);
			regen_apple(screen, snake, &apple);
		}
					
		
		clear(screen, ' ');
		draw_snake(screen, snake);
		draw_apple(screen, apple);
		
		flip(screen, 1, snake->list->length);

		next += dt;
		double wait = next - now_sec();

		if (wait > 0) {
			struct timespec s = { (time_t)wait, (long)((wait - (time_t)wait) * 1e9) };
			nanosleep(&s, NULL);
		}
	}

	free_screen(screen);
	free_snake(snake);
	free_apple(apple);
	return 0;

}
