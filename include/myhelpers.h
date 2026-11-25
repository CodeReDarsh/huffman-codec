#ifndef MYHELPERS_H
#define MYHELPERS_H

#include <stdbool.h>
#include <stddef.h>

int my_stoi(const char *str);
bool my_strcmp(const char *a, const char *b);
size_t my_strlen(const char *s);

bool isint(const char *str);
bool valid_blocksize(const char *size);

#endif // !MYHELPERS_H
