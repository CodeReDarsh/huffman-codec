#include "huff_helpers.h"
#include "debug.h"
#include "heap.h"
#include "huff.h"
#include <stdio.h>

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
  for (unsigned int i = 0; i < MAX_SYMBOLS; i++) {
    *(node_for_symbol + i) = NULL;
  }
}

void create_leaf(unsigned short byte) {
  NODE *leaf = nodes + num_nodes;
  *leaf = (NODE){.symbol = byte, .weight = 0};
  *(node_for_symbol + byte) = leaf;
  num_nodes++;
}

int buffer_and_build_histogram() {
  num_nodes = 0; // Temporarily holds number of leaves.
  unsigned int i, blocksize = ((unsigned int)global_options >> 16) + 1u;

  // Read bytes into current_block and create histogram.
  for (i = 0; i < blocksize; i++) {
    short byte = fgetc(stdin);

    // Success if empty, or break if block reached. fail otherwise.
    if (byte == EOF) {
      if (ferror(stdin)) {
        error("stdin byte read failed, i = %d\n", i);
        return -1;
      } else if (num_nodes == 0) {
        // Empty block
        return 0;
      }
      break;
    }

    byte = (unsigned char)byte;
    *(current_block + i) = byte;

    // Create leaf for byte if it doesn't exist.
    if (*(node_for_symbol + byte) == NULL) {
      create_leaf(byte);
    }
    // Update weight.
    ++(*(node_for_symbol + byte))->weight;
  }
  // For non-empty blocks add END symbol.
  create_leaf(256u);
  return i;
}

NODE *place_huffman_tree_node(NODE (*callback)(void)) {
  NODE *placed = (nodes + tail--);
  *placed = callback();

  // Update a parent node's childrens' parent pointers.
  if (placed->left != NULL) {
    placed->left->parent = placed;
  }
  if (placed->right != NULL) {
    placed->right->parent = placed;
  }

  // Update pointer to huffman tree leaf node in node_for_symbol.
  if (placed->left == NULL && placed->right == NULL) {
    *(node_for_symbol + placed->symbol) = placed;
  }
  return placed;
}

void build_huffman_tree() {
  while (heap_size > 1) {
    NODE *node1 = place_huffman_tree_node(extract_min);
    NODE *node2 = place_huffman_tree_node(extract_min);
    insert(node1, node2, node1->weight + node2->weight);
  }

  // Adding the root node from the heap (by now its the only node in the heap)
  // to its permanent spot as the root of the huffman tree.
  place_huffman_tree_node(extract_min);
}

void add_bit(unsigned char bit, unsigned char *buffer,
             unsigned char *bit_count) {
  *(buffer) = (*buffer << 1) | bit;
  if (++(*bit_count) == 8) {
    fputc(*buffer, stdout);
    *bit_count = 0;
  }
}

void encode_tree_postorder(NODE *root, unsigned char *buffer,
                           unsigned char *bit_count) {
  if (root->left == NULL && root->right == NULL) {
    add_bit(0, buffer, bit_count);
    return;
  }
  encode_tree_postorder(root->left, buffer, bit_count);
  encode_tree_postorder(root->right, buffer, bit_count);
  add_bit(1, buffer, bit_count);
}

void encode_leaves_postorder(NODE *root) {
  if (root->left == NULL && root->right == NULL) {
    if (root->symbol >= 0xff) {
      fputc(0xff, stdout);
    }
    fputc(root->symbol & 0xff, stdout);
    return;
  }
  encode_leaves_postorder(root->left);
  encode_leaves_postorder(root->right);
}

void write_huffman_code(short symbol, unsigned char *buffer,
                        unsigned char *bit_count) {
  NODE *node = *(node_for_symbol + symbol);

  // Set weights of internal nodes with bits of huffman code for symbol.
  while (node->parent != NULL) {
    if (node->parent->left == node) {
      node->parent->weight = 0;
    } else {
      node->parent->weight = 1;
    }
    node = node->parent;
  }

  // Trace from root to symbol and write huffman code bits to stdout.
  while (node->left != NULL && node->right != NULL) {
    add_bit((unsigned char)(node->weight), buffer, bit_count);
    if (node->weight == 0) {
      node = node->left;
    } else {
      node = node->right;
    }
  }
}

void encode_payload(int byte_count) {
  unsigned char buffer = 0, bit_count = 0;

  // Encode all data from current_block.
  for (int i = 0; i < byte_count; i++) {
    write_huffman_code(*(current_block + i), &buffer, &bit_count);
  }

  // Add END byte to coding.
  write_huffman_code(256u, &buffer, &bit_count);

  // Write remaining byte with padding, if needed.
  if (bit_count != 0) {
    fputc(buffer << (8 - bit_count), stdout);
  }
}

int set_node_count() {
  int high_byte = fgetc(stdin);
  if (high_byte == EOF) {
    return ferror(stdin) ? -1 : 1;
  }
  int low_byte = fgetc(stdin);
  if (low_byte == EOF || ferror(stdin)) {
    return -1;
  }
  high_byte = (high_byte << 8) | low_byte;
  return (high_byte >= 3 && high_byte <= 513 && high_byte % 2 != 0) ? high_byte
                                                                    : -1;
}

void stack_push(NODE node) {
  if (top <= tail) {
    *(nodes + top++) = node;
  }
}

NODE stack_pop() { return *(nodes + --top); }

int construct_tree_structure() {
  // Read the huffman tree order.
  int num_leaves = (num_nodes + 1) / 2;
  top = 0,
  tail = num_nodes -
         1; // Tracks stack top and final tree root positions on nodes array.
  int bits_remaining = num_nodes;

  for (int i = (num_nodes % 8 == 0) ? num_nodes / 8 : num_nodes / 8 + 1; i > 0;
       i--) {
    // Keep input byte in a short to check for EOF and also ensure right shift
    // only appends 0s.
    short byte = fgetc(stdin);

    if (byte == EOF || ferror(stdin)) {
      return -1;
    }

    // Use noades array low end as stack to build tree structure in high end.
    short mask = 1;
    for (char i = 7; i >= 0 && bits_remaining--; i--) {
      if (byte & (mask << i)) { // parent node
        if (top >= 2) {
          NODE *right = place_huffman_tree_node(stack_pop);
          NODE *left = place_huffman_tree_node(stack_pop);
          stack_push((NODE){
              .left = left,
              .right = right,
          });
        } else { // Incorrect order of nodes in post-order traversal. If there's
                 // a parent there has to be 2 leaves in the stack variable to
                 // pop. Hence return -1.
          return -1;
        }
      } else {
        stack_push((NODE){0});
      }
    }
  }

  // Place root node from stack and assign childrens' parent pointer.
  place_huffman_tree_node(stack_pop);
  return (top <= 0) ? 0 : -1;
}

int finalize_huffman_tree(NODE *root) {
  if (!root->left && !root->right) {
    short symbol = fgetc(stdin);
    if (symbol == EOF) {
      return -1;
    } else if (symbol == 0xff) {
      short next_byte = fgetc(stdin);
      if (next_byte == EOF) {
        return -1;
      } else if (next_byte == 0) {
        symbol = 256;
      }
    }
    root->symbol = symbol;
    *(node_for_symbol + symbol) = root;
    return 0;
  }

  if (finalize_huffman_tree(root->left) == -1 ||
      finalize_huffman_tree(root->right) == -1) {
    return -1;
  }
  return 0;
}
