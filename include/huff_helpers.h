#ifndef MYHELPERS_H
#define MYHELPERS_H

#include "debug.h"
#include "global.h"
#include "huff.h"
#include <stdbool.h>
#include <stdlib.h>

bool my_strcmp(const char *a, const char *b);
int parse_blocksize(const char *arg);
void reset_node_for_symbol();
void create_leaf(unsigned short byte);
int buffer_and_build_histogram();
void build_huffman_tree();
NODE *place_huffman_tree_node();

int tail;

#endif // !MYHELPERS_H
