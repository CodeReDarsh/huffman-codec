#ifndef MYHELPERS_H
#define MYHELPERS_H

#include "debug.h"
#include "global.h"
#include "huff.h"
#include <stdbool.h>

bool my_strcmp(const char *a, const char *b);
int parse_blocksize(const char *arg);
void reset_node_for_symbol();
void create_leaf(unsigned short byte);
int buffer_and_build_histogram();
void build_huffman_tree();
NODE *place_huffman_tree_node(NODE (*callback)(void));
void encode_tree_postorder(NODE *root, unsigned char *buffer,
                           unsigned char *bit_count);
void encode_leaves_postorder(NODE *root);
void add_bit(unsigned char bit, unsigned char *buffer,
             unsigned char *bit_count);
void encode_payload(int byte_count);
void write_huffman_code(short symbol, unsigned char *buffer,
                        unsigned char *bit_count);
NODE stack_pop();
void stack_push(NODE node);
int set_node_count();
int finalize_huffman_tree(NODE *root);
int construct_tree_structure();

int tail;
int top;

#endif // !MYHELPERS_H
