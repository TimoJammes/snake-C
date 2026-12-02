#ifndef SNAKE_APPLE_H_INCLUDED
#define SNAKE_APPLE_H_INCLUDED

#include "point.h"

struct Snake;
struct Screen;


const char APPLE_CHAR = 'O';

typedef struct Apple {
	Point pos;
} Apple;


void regen_apple(const struct Screen *screen, const struct Snake *snake, Apple **apple);
void free_apple(Apple *apple);
#endif
