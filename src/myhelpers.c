#include "myhelpers.h"
#include "debug.h"
#include "huff.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

bool my_strcmp(const char *a, const char *b) {
  while (*a != '\0' && *b != '\0') {
    if (*a != *b) {
      return false;
    }
    ++a, ++b;
  }
  return (*a == '\0' && *b == '\0');
}

int parse_blocksize(const char *arg) {
  int num = 0;
  for (int i = 0; *(arg + i) != '\0'; i++) {
    if (*(arg + i) < '0' || *(arg + i) > '9') {
      return -1;
    }

    num = num * 10 + (*(arg + i) - '0');

    if (num > MAX_BLOCK_SIZE) {
      return -1;
    }
  }
  return (num < MIN_BLOCK_SIZE) ? -1 : num - 1;
}

void reset_node_for_symbol() {
  for (size_t i = 0; i < MAX_SYMBOLS; i++) {
    *(node_for_symbol + i) = NULL;
  }
}

void create_leaf(unsigned short byte) {
  NODE *leaf = nodes + num_nodes;
  *leaf = (NODE){.symbol = byte, .weight = 0};
  *(node_for_symbol + byte) = leaf;
  num_nodes++;
}
