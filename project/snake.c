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

void snake_add_length(Snake *snake, const struct Screen *screen, const Point dir, const int n_nodes) {
	assert(!(dir.y != 0 && dir.x != 0));
	assert(!(dir.y == 0 && dir.x == 0));

	for (int i=0; i < n_nodes; i++) {
		Node *tail = snake->list->tail;
		int y = wrap(tail->pos.y + dir.y, screen->height);
		int x = wrap(tail->pos.x + dir.x, screen->width);

		Point pos = {y, x};
		Node *node = init_node(pos);
		append_node(snake->list, node);
	}


}

Point snake_tail_dir(Snake *snake) {
	assert(snake->list->length > 1);
	
	Node *node = snake->list->head;

	while (node->next->next != NULL) {
		node = node->next;
	}
	
	return point_min(node->next->pos, node->pos);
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

bool snake_usable_key(const Snake *snake, const Key key) {
	switch (key) {
		case KEY_LEFT:
		case KEY_RIGHT:
			return snake->dir_x == 0;
		case KEY_UP:
		case KEY_DOWN:
			return snake->dir_y == 0;
		default:
			return false;
	}
}

void free_snake(Snake *snake) {
	
	free(snake_present);
	free_list(snake->list);
	free(snake);
}
