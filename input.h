/* input.h - Module 1 */
#ifndef INPUT_H
#define INPUT_H
#include "common.h"

/* Reads and checks the CSV file.
   Returns 0 on success. On any error it prints the message to stderr
   and returns non-zero. */
int read_records(const char *path, Record recs[], int *count);

#endif
