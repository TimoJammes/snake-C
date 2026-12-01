#include <stdlib.h>

#include "linked_list.h"
#include "snake.h"
#include "terminal.h"
#include "utils.h"
#include "config.h"

bool snake_present[SCREEN_HEIGHT * SCREEN_WIDTH] = {0};

Snake *init_snake(const int y, const int x) {

	Snake *snake = malloc(sizeof *snake);
	snake->list = init_list();
	
	snake->dir_x = 1;
	snake->dir_y = 0;

	Point pos = {y, x};

	Node *node = init_node(pos);
	append_node(snake->list, node);

	return snake;
}

void update_snake(Snake *snake, const Key key, const int screen_height, const int screen_width) {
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

        int x = snake->list->head->pos.x;
	int y = snake->list->head->pos.y;
	
	x += snake->dir_x;
	y += snake->dir_y;
	
	x = wrap(x, screen_width);
	y = wrap(y, screen_height);

	Node *node = snake->list->head;
	Point prev_pos = {y, x};
	Point curr_pos;
	
	while (node) {
		curr_pos = node->pos;
		node->pos = prev_pos;
		prev_pos = curr_pos;
		node = node->next;
	}
		
}

void free_snake(Snake *snake) {
	
	free_list(snake->list);
	free(snake);
}
