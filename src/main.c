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
  if (validargs(argc, argv))
    USAGE(*argv, EXIT_FAILURE);
  debug("Options: 0x%x", global_options);
  if (global_options & 1)
    USAGE(*argv, EXIT_SUCCESS);

  decompress_block();

  return EXIT_SUCCESS;
}

/*
 * Self reminder: All non-main functions should be in another file not named main.c
 */
