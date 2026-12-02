#include "point.h"


bool point_eq(Point p1, Point p2) {
	return p1.x == p2.x && p1.y == p2.y;
}

Point point_min(Point p1, Point p2) {
	Point p = {p1.y-p2.y, p1.x-p2.x};
	return p;
}
