#ifndef MYHELPERS_H
#define MYHELPERS_H

#include <stdbool.h>
#include <stddef.h>
#include "huff.h"

bool my_strcmp(const char *a, const char *b);
int parse_blocksize(const char *arg);
void reset_node_for_symbol();
void create_leaf(unsigned short byte);

#endif // !MYHELPERS_H
