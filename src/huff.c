#include <stdio.h>
#include <stdlib.h>

#include "debug.h"
#include "global.h"
#include "heap.h"
#include "huff.h"
#include "huff_helpers.h"

#ifdef _STRING_H
#error "Do not #include <string.h>."
#endif

#ifdef _STRINGS_H
#error "Do not #include <strings.h>. "
#endif

#ifdef _CTYPE_H
#error "Do not #include <ctype.h>. "
#endif

/*
 * IMPORTANT: DON'T use any array brackets (i.e. [ and ]) and
 * DON'T declare any arrays or allocate any storage with malloc().
 * The purpose of this restriction is to force myslef to use pointers.
 * Variables to hold the nodes of the Huffman tree and other data have
 * been pre-declared for in const.h.
 *
 * IMPORTANT: DON'T use floating point arithmetic or declare
 * any "float" or "double" variables.
 */

/**
 * @brief Reads one block of data from standard input and emits corresponding
 * compressed data to standard output.
 * @details This function reads raw binary data bytes from the standard input
 * until the specified block size has been read or until EOF is reached.
 * It then applies a data compression algorithm to the block and outputs the
 * compressed block to the standard output.  The block size parameter is
 * obtained from the global_options variable.
 *
 * @return 0 if compression completes without error, -1 if an error occurs.
 */
int compress_block() {
  reset_node_for_symbol();
  int ret = buffer_and_build_histogram();

  if (ret == -1) {
    return -1;
  } else if (ret == -2) {
    return 0;
  }

  // Heapify histogram.
  heap_size = num_nodes; // Number of leaves/nodes in the heap
  build_min_heap();

  // num_nodes now holds the actual number of nodes the huffman tree should have.
  num_nodes = 2 * num_nodes - 1;
  tail = num_nodes - 1;

  // Buid huffman tree in place.
  build_huffman_tree();

  return 0;
}

/**
 * @brief Validates command line arguments passed to the program.
 * @details This function will validate all the arguments passed to the
 * program, returning 0 if validation succeeds and -1 if validation fails.
 * Upon successful return, the selected program options will be set in the
 * global variable "global_options", where they will be accessible
 * elsewhere in the program.
 *
 * @param argc The number of arguments passed to the program from the CLI.
 * @param argv The argument strings passed to the program from the CLI.
 * @return 0 if validation succeeds and -1 if validation fails.
 * Refer to the homework document for the effects of this function on
 * global variables.
 * @modifies global variable "global_options" to contain a bitmap representing
 * the selected options.
 */
int validargs(int argc, char **argv) {
  global_options = 0u;

  if (argc >= 2 && my_strcmp(*(argv + 1), "-h")) {
    global_options |= 0x1u;
  } else if (argc == 2) {
    if (my_strcmp(*(argv + 1), "-d")) {
      global_options |= 0xffff0004u;
    } else if (my_strcmp(*(argv + 1), "-c")) {
      global_options |= 0xffff0002u;
    }
  } else if (argc == 4 && (my_strcmp(*(argv + 1), "-c")) && my_strcmp(*(argv + 2), "-b")) {
    int blocksize = parse_blocksize(*(argv + 3));
    if (blocksize != -1) {
      global_options |= (((unsigned)blocksize << 16) | 0x2u);
    } else {
      global_options = 0u;
    }
  } else {
    global_options = 0u;
  }

  return (global_options) ? 0 : -1;
}
