#ifndef SNAKE_POINT_H_INCLUDED
#define SNAKE_POINT_H_INCLUDED

typedef struct Point {
	int y;
	int x;
} Point;

bool point_eq(Point p1, Point p2);
Point point_min(Point p1, Point p2);
#endif
