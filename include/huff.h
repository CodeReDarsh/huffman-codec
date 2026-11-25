/*
 * DO NOT MODIFY THE CONTENTS OF THIS FILE.
 */
#ifndef HUFF_H
#define HUFF_H

/*
/*
 * The smallest block size that may be specified by the user.
 */
#define MIN_BLOCK_SIZE (1024)

/*
 * The largest block size that may be specified by the user.
 */
#define MAX_BLOCK_SIZE (65536)

/*
 * Buffer to hold the block currently being compressed.
 */
unsigned char current_block[MAX_BLOCK_SIZE];

#endif
