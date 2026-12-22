#include "heap.h"
#include "huff.h"

void min_heapify(unsigned int i) {
  unsigned int left = 2 * i + 1;
  unsigned int right = 2 * i + 2;
  unsigned int smallest = i;

  if (left < heap_size && (nodes + left)->weight < (nodes + smallest)->weight) {
    smallest = left;
  }
  if (right < heap_size &&
      (nodes + right)->weight < (nodes + smallest)->weight) {
    smallest = right;
  }
  if (smallest != i) {
    swap_nodes((nodes + i), (nodes + smallest));
    min_heapify(smallest);
  }
}

void build_min_heap() {
  for (int i = (heap_size / 2) - 1; i >= 0; i--) {
    min_heapify(i);
  }
}

void swap_nodes(NODE *a, NODE *b) {
  NODE temp = *a;
  *a = *b;
  *b = temp;
}

NODE extract_min() {
  NODE min = *nodes;
  *(nodes) = *(nodes + heap_size-- - 1);
  min_heapify(0);
  return min;
}

void sift_up(unsigned int i) {
  while (i > 0) {
    unsigned int parent = (i - 1) / 2;

    if ((nodes + parent)->weight <= (nodes + i)->weight)
      break;

    swap_nodes(nodes + parent, nodes + i);
    i = parent;
  }
}

void insert(NODE *left, NODE *right, int weight) {
  *(nodes + heap_size) = (NODE){
      .left = left,
      .right = right,
      .weight = weight,
  };
  sift_up(++heap_size - 1);
}
