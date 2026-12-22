# Huffman Codec

A command-line utility written in C that compresses and decompresses binary data using block-based Huffman coding. The program assigns shorter, prefix-free bit codes to frequently occurring bytes and longer codes to less frequent bytes, allowing the original data to be recovered without loss.

## Features

- Lossless compression and decompression of arbitrary binary data.
- Configurable compression block sizes from 1 KiB to 64 KiB (64 KiB by default).
- Streaming input and output through standard streams, compatible with Unix pipes.
- In-place Huffman tree construction using a binary min-heap and preallocated node storage.
- Bit-packed tree serialization, stack-based tree reconstruction, and an explicit end-of-block symbol.
- Detection of truncated blocks and malformed tree descriptions.

## Build

Requires GCC (GNU C11), GNU Make, and the [Criterion development library](https://github.com/snaipe/criterion) for the test executable. On Ubuntu/Debian:

```sh
sudo apt install build-essential libcriterion-dev
make
```

## Usage

```sh
# Compress a file
bin/huff -c < input.txt > compressed.huff

# Compress with a smaller block size (in bytes)
bin/huff -c -b 1024 < input.txt > compressed.huff

# Decompress a file
bin/huff -d < compressed.huff > output.txt

# Verify a lossless round trip
cmp input.txt output.txt

# Display help
bin/huff -h
```

The compressed format is specific to this codec; it is not a ZIP or gzip archive.

## Testing

Build with AddressSanitizer and UndefinedBehaviorSanitizer, then run the Criterion test suite:

```sh
make -B debug
mkdir -p test_output/{compress_test_suite,compress_system_suite,emit_huffman_tree_suite,read_huffman_tree_suite,decompress_test_suite,decompress_system_suite}
UBSAN_OPTIONS=print_stacktrace=1 bin/huff_tests -j1
```

The provided tests cover argument parsing, compression, tree reconstruction, decompression, and malformed input.

## Project layout

| Path | Purpose |
| --- | --- |
| `src/main.c` | Command-line entry point |
| `src/huff.c` | Codec operations and argument validation |
| `src/huff_helpers.c` | Tree operations and bit-level encoding helpers |
| `src/heap.c` | Binary min-heap |
| `include/` | Headers and shared data structures |
| `tests/` | Unit and system tests |


## How it works

The codec processes input in independent blocks of up to 64 KiB. Each block
gets its own Huffman tree based on the frequency of its symbols.

Compression consists of four steps:

1. Buffer the input block and build a frequency histogram.
2. Construct a Huffman tree by repeatedly merging the two lowest-weight nodes.
3. Serialize the tree structure and its leaf symbols.
4. Encode the input using the tree's prefix codes, followed by an END symbol.

### Compressed block format

```text
┌────────────┬───────────────┬──────────────┬─────────────────┐
│ Node count │ Tree topology │ Leaf symbols │ Encoded payload │
│  2 bytes   │  Bit-packed   │   Postorder  │   Data + END    │
└────────────┴───────────────┴──────────────┴─────────────────┘
```

The tree topology is represented using a postorder traversal, where
`0` represents a leaf and `1` represents an internal node.
Both the topology and payload are padded to byte boundaries.

For example, compressing `AAAAB` produces the following tree:

```text
              (5)
             /   \
            0     1
           /       \
         (1)       A (4)
        /   \
       0     1
      /       \
   END (0)    B (1)

   Symbol   Frequency   Code
   ─────────────────────────
   A        4           1
   B        1           01
   END      0           00
```

The resulting compressed block is encoded as:

| Field | Representation | Hexadecimal |
| --- | --- | --- |
| Node count | 5 nodes, big-endian | `00 05` |
| Tree topology | `00101` + padding | `28` |
| Leaf symbols | `END`, `B`, `A` | `FF 00 42 41` |
| Payload | `1 1 1 1 01 00` | `F4` |

```text
Input:    AAAAB
Output:   00 05 28 FF 00 42 41 F4
```

The decoder reconstructs the tree from its serialized description using
a stack, then traverses it one bit at a time, emitting a byte whenever it
reaches a leaf. Encountering the END symbol marks the end of the block.

For small inputs, tree metadata may outweigh the compression savings.

## Implementation notes

The implementation focuses on minimizing auxiliary storage, reusing
memory, and performing bit-level operations without dynamic allocation.

### In-place tree construction

A single preallocated array of 513 nodes serves three purposes:
a binary min-heap during compression, a stack during decompression,
and permanent storage for the Huffman tree.

```text
              nodes[513]
┌──────────────────────────────────────────────────┐
│ Heap / Stack  →  │ Free space │ ← Finalized nodes│
└──────────────────────────────────────────────────┘
 Low index                              High index
```

Temporary nodes occupy the low end of the array, while finalized nodes
are placed from the high end toward the low end. The completed tree
occupies a contiguous region with its root at index zero.

The heap is constructed in O(k) time using bottom-up heapification,
where k is the number of leaves. Insertions and extractions take
O(log k) time.

### Other optimizations

| Technique | Implementation and benefit |
| --- | --- |
| Direct-address lookup | A 257-entry pointer table maps symbols to leaf nodes in O(1) time. |
| Histogram storage reuse | Frequencies are recorded directly in leaf nodes while buffering input, eliminating a separate histogram array. |
| Node weight repurposing | After tree construction, internal-node weights temporarily store branch directions, eliminating the need for a separate code table or reversal buffer. |
| Compact serialization | Tree topology requires only one bit per node, excluding byte-alignment padding. Reconstruction takes linear time in the number of nodes. |
| Streaming decompression | Decoded bytes are emitted immediately without buffering the entire decompressed block. |
| Bit-packed configuration | Operation flags and `block_size - 1` are stored in a single 32-bit integer. |

Working memory remains bounded independently of input file size,
using a 64 KiB input buffer, 513 node slots, a 257-entry pointer table,
and traversal state.
