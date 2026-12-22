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
 * @brief Emits a description of the Huffman tree used to compress the current
 * block.
 * @details This function emits, to the standard output, a description of the
 * Huffman tree used to compress the current block.  Refer to the assignment
 * handout for a detailed specification of the format of this description.
 */
void emit_huffman_tree() {
  // Write the number of nodes in big endian order to stdout.
  fputc((num_nodes >> 8), stdout);
  fputc(num_nodes, stdout);

  // Write the encoded post-order traversal of the tree.
  unsigned char buffer = 0, bit_count = 0;
  encode_tree_postorder(nodes, &buffer, &bit_count);

  // Write remaining byte with padding, if needed.
  if (bit_count != 0) {
    fputc(buffer << (8 - bit_count), stdout);
  }

  // Write leaves in post-order.
  buffer = 0, bit_count = 0;
  encode_leaves_postorder(nodes);
}

/**
 * @brief Reads a description of a Huffman tree and reconstructs the tree from
 * the description.
 * @details  This function reads, from the standard input, the description of a
 * Huffman tree in the format produced by emit_huffman_tree(), and it
 * reconstructs the tree from the description.  Refer to the assignment handout
 * for a specification of the format for this description, and a discussion of
 * how the tree can be reconstructed from it.
 *
 * @return 0 if the tree is read and reconstructed without error, 1 if EOF is
 * encountered at the start of a block, otherwise -1 if an error occurs.
 */
int read_huffman_tree() {
  // Read the number of nodes in the tree.
  num_nodes = set_node_count(); // Returns -1 if num_nodes < 3 or the
                                // appropriate error code.
  if (num_nodes <= 1) {
    return num_nodes;
  }

  // Build tree structure from description.
  if (construct_tree_structure()) {
    return -1;
  }

  reset_node_for_symbol();

  // Traverse tree and assign leaf node symbols and pointers. Also check if END
  // symbol was encoded.
  if (finalize_huffman_tree(nodes) || !*(node_for_symbol + 256)) {
    return -1;
  }

  return 0;
}

/**
 * @brief Reads one block of data from standard input and emits corresponding
 * compressed data to standard output.
 * @details This function reads raw binary data bytes from the standard input
 * until the specified block size has been read or until EOF is reached.
 * It then applies a data compression algorithm to the block and outputs the
 * compressed block to the standard output. The block size parameter is obtained
 * from the global_options variable.
 *
 * @return 0 if compression completes without error, -1 if an error occurs.
 */
int compress_block() {
  reset_node_for_symbol();

  // Write bytes into temporary buffer and build histogram.
  int byte_count = buffer_and_build_histogram();

  // Return -1 if building the histogram failed or 0 without encoding anything
  // if it was an empty block.
  if (byte_count < 1) {
    return byte_count;
  }

  // Heapify histogram.
  heap_size = num_nodes; // Number of leaves/nodes in the heap
  build_min_heap();

  // num_nodes now holds the actual number of nodes the huffman tree should
  // have.
  num_nodes = 2 * num_nodes - 1;
  tail = num_nodes - 1;

  build_huffman_tree();
  emit_huffman_tree();
  encode_payload(byte_count);

  return 0;
}

/**
 * @brief Reads one block of compressed data from standard input and writes
 * the corresponding uncompressed data to standard output.
 * @details This function reads one block of compressed data from the standard
 * input, it decompresses the block, and it outputs the uncompressed data to
 * the standard output.  The input data blocks are assumed to be in the format
 * produced by compress(). A clean EOF before the first byte of a new block
 * signals normal end of input. EOF within a header or payload is an error.
 *
 * @return 0 if a complete block is decoded (END symbol reached),
 * 1 if clean EOF is encountered before the first byte of a new block,
 * or -1 on malformed or truncated input or an I/O error.
 */
int decompress_block() {
  int ret = read_huffman_tree();
  if (ret != 0) {
    return ret;
  }

  int byte;
  NODE *ptr = nodes;
  unsigned char mask = 1u;
  while ((byte = fgetc(stdin)) != EOF) {
    for (char i = 7; i >= 0; i--) {
      if (((unsigned char)byte) & (mask << i)) { // If 1 go right.
        ptr = ptr->right;
      } else { // Else go left.
        ptr = ptr->left;
      }

      // Check if you're at a leaf and print its symbol to stdout.
      if (!ptr->left || !ptr->right) {
        if (ptr->symbol == 256) {
          return 0;
        } else if (fputc(ptr->symbol, stdout) == EOF) {
          return -1;
        }
        ptr = nodes;
      }
    }
  }

  // Return -1 for any reason the loop ends before returning.
  return -1;
}

/**
 * @brief Reads raw data from standard input, writes compressed data to
 * standard output.
 * @details This function reads raw binary data bytes from the standard input in
 * blocks of up to a specified maximum number of bytes or until EOF is reached,
 * it applies a data compression algorithm to each block, and it outputs the
 * compressed blocks to standard output.  The block size parameter is obtained
 * from the global_options variable.
 *
 * @return 0 if compression completes without error, -1 if an error occurs.
 */
int compress() {
  do {
    if (compress_block() == -1) {
      return -1;
    }
  } while (!feof(stdin));

  return (fflush(stdout) == EOF) ? -1 : 0;
}

/**
 * @brief Reads compressed data from standard input, writes uncompressed
 * data to standard output.
 * @details This function reads blocks of compressed data from the standard
 * input until EOF is reached, it decompresses each block, and it outputs
 * the uncompressed data to the standard output.  The input data blocks
 * are assumed to be in the format produced by compress().
 *
 * @return 0 if decompression completes without error, -1 if an error occurs.
 */
int decompress() {
  int ret;
  while ((ret = decompress_block()) == 0) {
    if (fflush(stdout) == EOF) {
      return -1;
    }
  }

  return (ret == 1 && fflush(stdout) != EOF) ? 0 : -1;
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
  } else if (argc == 4 && (my_strcmp(*(argv + 1), "-c")) &&
             my_strcmp(*(argv + 2), "-b")) {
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
