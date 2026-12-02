#include <stdlib.h>

#include "apple.h"
#include "point.h"
#include "linked_list.h"
#include "snake.h"
#include "display.h"
#include "utils.h"

void regen_apple(const struct Screen *screen, const struct Snake *snake, Apple **apple) {

	if (*apple != NULL) {
		free(*apple);
		*apple = NULL;
	}
	
	Point pos;
	for (;;) {
		int y = wrap(rand(), screen->height);
		int x = wrap(rand(), screen->width);
		pos = (Point){y, x};
		
		Node *node = snake->list->head;

		bool overlap = 0;
		while(node != NULL) {
			if (point_eq(pos, node->pos))
				overlap = 1;
			node = node->next;	
		}
		
		if (overlap == 0)
			break;
	}

	*apple = malloc(sizeof **apple);
	(*apple)->pos = pos;
	
	//return apple;
}

void free_apple(Apple *apple) {
	free(apple);
	apple = NULL;
}
