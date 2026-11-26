#include "myhelpers.h"
#include "debug.h"
#include "huff.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

size_t my_strlen(const char *s) {
  size_t len;
  for (len = 0; *s != '\0'; len++, s++)
    ;
  return len + 1;
}

int my_stoi(const char *str) {
  int num = 0;
  bool neg = false;

  if (*str == '-') {
    neg = true;
    str++;
  }
  for (int i = 0; *str != '\0'; str++, i++) {
    num = num * 10 + (*str - '0');
  }

  return (neg) ? -num : num;
}

bool my_strcmp(const char *a, const char *b) {
  while (*a != '\0' && *b != '\0') {
    if (*a != *b)
      return false;
    ++a, ++b;
  }
  return (*a == '\0' && *b == '\0');
}

bool isint(const char *str) {
  if (*str == '\0' ||
      (*(str + 1) == '\0' && (*str != '-' && (*str < '0' || *str > '9'))))
    return false;
  for (int i = 1; *(str + i) != '\0'; i++) {
    if (*(str + i) < '0' || *(str + i) > '9')
      return false;
  }
  return true;
}

bool valid_blocksize(char *arg) {
  if (!isint(arg))
    return false;
  int size = my_stoi(arg);
  if (size < MIN_BLOCK_SIZE || size > MAX_BLOCK_SIZE)
    return false;
  return true;
}
