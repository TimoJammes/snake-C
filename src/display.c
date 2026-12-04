#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "display.h"
#include "snake.h"
#include "point.h"
#include "linked_list.h"
#include "utils.h"
#include "apple.h"

const int DO_BORDER = 1;
const int DO_SCORE = 1;
int has_drawn = 0;

Screen *init_screen(const int height, const int width) {
	Screen *screen = malloc(sizeof *screen);
	
	screen->array = malloc(height * width * sizeof(char));
	
	screen->height = height;
	screen->width = width;

	return screen;
}
	
	
void clear(const Screen *screen, const char fill_char) {
	memset(screen->array, fill_char, screen->height * screen->width * sizeof(char));	
}

void set_cell(const Screen *screen, const Point pos, const char fill_char) {
	screen->array[pos_to_idx(pos, screen->width)] = fill_char;
}

void draw_snake(const Screen *screen, const struct Snake *snake) {
	
	char head_char;
	if (snake->dir_x == 1)
		head_char = SNAKE_HEAD_RIGHT_CHAR;
	else if (snake->dir_x == -1)
		head_char = SNAKE_HEAD_LEFT_CHAR;
	else if (snake->dir_y == 1)
		head_char = SNAKE_HEAD_DOWN_CHAR;
	else
		head_char = SNAKE_HEAD_UP_CHAR;

	set_cell(screen, snake->list->head->pos, head_char);

	Node *node = snake->list->head;
	
	node = node->next;

        while (node) {
		set_cell(screen, node->pos, 'x');
                node = node->next;
        }
}

void draw_apple(const Screen *screen, const struct Apple *apple) {
	set_cell(screen, apple->pos, APPLE_CHAR);
}

void flip(const Screen *screen, const int horiz_spacing, const int score) {
	
	
	fputs("\033[H", stdout);
	char *s;
	
	if (DO_SCORE || DO_BORDER) {
		s = calloc((horiz_spacing + 1) * screen->width, sizeof *s);
	}	
	if (DO_SCORE) {
		strcpy(s, "Score: ");
		sprintf(s+strlen(s), "%d", score);
		printf("%s\n", s);
	}

	if (DO_BORDER) {	
		//s = calloc((horiz_spacing + 1) * screen->width, sizeof *s);
		s[(horiz_spacing + 1) * screen->width - 1] = '\0';
		memset(s, '-', (horiz_spacing + 1) * screen->width - 1);
		
		printf("\u250C%s\u2510\n", s);
	}

	for (int i=0; i < screen->height; i++) {
		if (DO_BORDER)
			putchar('|');
		for (int j=0; j < screen->width; j++) {
			putchar(screen->array[i * screen->width + j]);

			if (j == screen->width - 1)
				continue;
			for (int k=0; k < horiz_spacing; k++)
				putchar(' ');
		}
		if (DO_BORDER)
			putchar('|');
		putchar('\n');
	}
	if (DO_BORDER) {
		printf("\u2514%s\u2518\n", s);
		free(s);
	}
	fflush(stdout);
}

void free_screen(Screen *screen) {
	free(screen->array);
	screen->array = NULL;
	free(screen);
	screen = NULL;
}
