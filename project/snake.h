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


Snake *init_snake(struct Screen *screen, const Point pos);
//returns -1 if snake collides with itself; 0 if snake survives update
int update_snake(Snake *snake, const Key key, const int screen_height, const int screen_width);
void free_snake(Snake *snake);
#endif
