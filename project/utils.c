#include <assert.h>

#include "utils.h"


int wrap(int k, int n) {
	assert(n > 0);
	k %= n;
	k = k < 0 ? k + n : k;
	return k;
}
