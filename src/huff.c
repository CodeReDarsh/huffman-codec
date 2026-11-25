#include <stdio.h>
#include <stdlib.h>

#include "debug.h"
#include "global.h"
#include "huff.h"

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
             my_strcmp(*(argv + 2), "-b") && valid_blocksize(*(argv + 3))) {
    unsigned int blocksize = my_stoi((*(argv + 3))) - 1;
    global_options |= ((blocksize << 16) | 0x2u);
  } else {
    global_options = 0u;
  }

  debug("global_options: %x\n", (unsigned)global_options);
  return (global_options) ? 0 : -1;
}
