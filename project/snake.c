#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "linked_list.h"
#include "snake.h"
#include "terminal.h"
#include "utils.h"
#include "config.h"
#include "display.h"
bool *snake_present;

Snake *init_snake(const struct Screen *screen, const Point pos) {
	
	snake_present = calloc(screen->height * screen->width, sizeof *snake_present);
	memset(snake_present, 0, screen->height * screen->width);

	Snake *snake = malloc(sizeof *snake);
	snake->list = init_list();
	
	snake->dir_x = 1;
	snake->dir_y = 0;

	Node *node = init_node(pos);
	append_node(snake->list, node);

	return snake;
}

void snake_add_length(Snake *snake, const struct Screen *screen, const int dir_y, const int dir_x, const int n_nodes) {
	assert(!(dir_y != 0 && dir_x != 0));
	assert(!(dir_y == 0 && dir_x == 0));

	for (int i=0; i < n_nodes; i++) {
		Node *tail = snake->list->tail;
		int y = wrap(tail->pos.y + dir_y, screen->height);
		int x = wrap(tail->pos.x + dir_x, screen->width);

		Point pos = {y, x};
		Node *node = init_node(pos);
		append_node(snake->list, node);
	}


}

void update_snake_dir(Snake *snake, const Key key) {
	switch (key) {
                case KEY_LEFT:
			if (snake->dir_x == 0) {
				snake->dir_x = -1;
				snake->dir_y = 0;
			}
			break;
		case KEY_RIGHT:
			if (snake->dir_x == 0) {
				snake->dir_x = 1;
				snake->dir_y = 0;
			}
			break;
		case KEY_UP:
			if (snake->dir_y == 0) {
				snake->dir_y = -1;
				snake->dir_x = 0;
			}
			break;
		case KEY_DOWN:
			if (snake->dir_y == 0) {
				snake->dir_y = 1;
				snake->dir_x = 0;
			}
			break;
		default:
			break;
	}
}

int update_snake_pos(Snake *snake, const int screen_height, const int screen_width) {

        int x = snake->list->head->pos.x;
	int y = snake->list->head->pos.y;
	
	x += snake->dir_x;
	y += snake->dir_y;
	
	x = wrap(x, screen_width);
	y = wrap(y, screen_height);

	Node *node = snake->list->head;
	Point prev_pos = {y, x};
	Point curr_pos;
	
	memset(snake_present, 0, screen_height * screen_width);
 	
	while (node) {
		curr_pos = node->pos;
		node->pos = prev_pos;
		
		int idx = pos_to_idx(node->pos, screen_width);
		if (snake_present[idx])
			return -1;
		else
			snake_present[idx] = 1;		
		
		prev_pos = curr_pos;
		node = node->next;
	}

	return 0;		
}

void free_snake(Snake *snake) {
	
	free(snake_present);
	free_list(snake->list);
	free(snake);
}
