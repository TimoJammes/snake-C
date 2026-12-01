#include <stdlib.h>

#include "linked_list.h"
#include "point.h"

LinkedList *init_list(void) {

	LinkedList *list = malloc(sizeof *list);
	
	list->head = NULL;
	list->tail = NULL;
	list->length = 0;

	return list;	
}

Node *init_node(const Point pos) {
	Node *node = malloc(sizeof *node);
	node->pos = pos;
	node->next = NULL;
	return node;
}

void append_node(LinkedList *list, Node *node) {
	if (list->head == NULL) {
		list->head = node;
		list->tail = list->head;
		list->head->next = list->tail;
	}
	else if (list->head == list->tail){
		list->tail = node;
		list->head->next = list->tail;
	}
	else {
		list->tail->next = node;
		list->tail = node;
	}

	list->length++;
}

void free_node(Node *node) {
	free(node);
}

void free_list(LinkedList *list) {
	Node *node = list->head;
	Node *next;
	while (node != NULL) {
		next = node->next;
		free(node);
		node=next;
	}
	free(list);
}
