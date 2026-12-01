#include <assert.h>

#include "utils.h"
#include "point.h"

int wrap(int k, int n) {
	assert(n > 0);
	k %= n;
	k = k < 0 ? k + n : k;
	return k;
}

int pos_to_idx(Point pos, int arr_width) {
	return pos.y * arr_width + pos.x;
}
