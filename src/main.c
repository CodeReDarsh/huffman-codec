#include <stdio.h>
#include <stdlib.h>

#include "debug.h"
#include "global.h"

#ifdef _STRING_H
#error "Do not #include <string.h>."
#endif

#ifdef _STRINGS_H
#error "Do not #include <strings.h>."
#endif

#ifdef _CTYPE_H
#error "Do not #include <ctype.h>."
#endif

int main(int argc, char **argv) {
  int ret;
  if (validargs(argc, argv)) {
    USAGE(*argv, EXIT_FAILURE);
  }

  if (global_options & 1) {
    USAGE(*argv, EXIT_SUCCESS);
  } else if (global_options & 2) {
    ret = compress();
  } else if (global_options & 4) {
    ret = decompress();
  }
  return (ret) ? EXIT_FAILURE : EXIT_SUCCESS;
}

/*
 * Self reminder: All non-main functions should be in another file not named
 * main.c
 */
