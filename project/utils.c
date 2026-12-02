#include <assert.h>
#include <time.h>

#include "utils.h"
#include "point.h"
#include "terminal.h"

int wrap(int k, int n) {
	assert(n > 0);
	k %= n;
	k = k < 0 ? k + n : k;
	return k;
}

int pos_to_idx(Point pos, int arr_width) {
	return pos.y * arr_width + pos.x;
}

double now_sec(void) {
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	
	return ts.tv_sec + ts.tv_nsec / 1e9;
}

bool is_arrow_key(Key key) {
	switch (key) {
		case KEY_UP:
		case KEY_DOWN:
		case KEY_RIGHT:
		case KEY_LEFT:
			return true;
		default:
			return false;
	}
}
