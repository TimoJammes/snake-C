#ifndef SNAKE_DISPLAY_H_INCLUDED
#define SNAKE_DISPLAY_H_INCLUDED

struct Snake;
struct Apple;
#include "point.h"

typedef struct Screen {
	char *array;
	int height;
	int width;

} Screen;

Screen *init_screen(const int height, const int width);
void clear(const Screen *screen, const char fill_char);
void set_cell(const Screen *screen, const Point pos, const char fill_char);
void draw_snake(const Screen *screen, const struct Snake *snake);
void draw_apple(const Screen *screen, const struct Apple *apple);
void flip(const Screen *screen, const int horiz_spacing, const int score);
void free_screen(Screen *screen);
#endif
