#ifndef SNAKE_LINKED_LIST_H_INCLUDED
#define SNAKE_LINKED_LIST_H_INCLUDED

#include "point.h"

typedef struct Node {
	Point pos;
	struct Node *next;

} Node;

typedef struct LinkedList {
	Node *head;
	Node *tail;
	int length;
} LinkedList;


LinkedList *init_list(void);
Node *init_node(const Point pos);
void append_node(LinkedList *list, Node *node);
void free_list(LinkedList *list);
void free_node(Node *node);
#endif
