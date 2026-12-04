#ifndef SNAKE_SNAKE_H_INCLUDED
#define SNAKE_SNAKE_H_INCLUDED

typedef struct LinkedList LinkedList;
#include "terminal.h"
struct Screen;

#define SNAKE_HEAD_UP_CHAR '^'
#define SNAKE_HEAD_DOWN_CHAR 'v'
#define SNAKE_HEAD_LEFT_CHAR '<'
#define SNAKE_HEAD_RIGHT_CHAR '>'

typedef struct Snake {
	LinkedList *list;
	int dir_x;
	int dir_y;
} Snake;


Snake *init_snake(const struct Screen *screen, const Point pos);
//adds n_nodes to tail of snake in direction dir
void snake_add_length(Snake *snake, const struct Screen *screen, const Point dir, const int n_nodes);
//returns direction of tail - tail->prev
Point snake_tail_dir(Snake *snake);
//returns -1 if snake collides with itself; 0 if snake survives update
void update_snake_dir(Snake *snake, const Key key);
int update_snake_pos(Snake *snake, const int screen_height, const int screen_width);
bool snake_usable_key(const Snake *snake, const Key key);
void free_snake(Snake *snake);
#endif
