#ifndef SNAKE_UTILS_H_INCLUDED
#define SNAKE_UTILS_H_INCLUDED

#include "point.h"
#include "terminal.h"

//k % n with k >= 0 enforced
int wrap(int k, int n);
//maps pos.x, pos.y to idx in array of "width" arr_width (array.size / arr_height = arr_width)
int pos_to_idx(Point pos, int arr_width);
double now_sec(void);

bool is_arrow_key(Key key);
#endif
