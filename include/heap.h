#ifndef HEAP_H
#define HEAP_H

#include "huff.h"

void min_heapify(unsigned int i);
void build_min_heap();
void swap_nodes(NODE *parent, NODE *child);
NODE extract_min();
void insert(NODE *left, NODE *right, int weight);
void sift_up(unsigned int i);
int heap_size;

#endif // !HEAP_H
