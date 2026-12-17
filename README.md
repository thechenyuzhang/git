# A streaming XOR checksum in C

Why do `ABC` and `CBA` have the same two-byte checksum? The program reads standard input once, alternating between two accumulators. Swapping the first and last characters sends them to the same lane in reverse order.

| Byte read | Lane 0 in hex | Lane 1 in hex |
| --- | --- | --- |
| `A` | `41` | `00` |
| `B` | `41` | `42` |
| `C` | `41 XOR 43 = 02` | `42` |

This keeps memory use independent of input length. It also makes collisions trivial. The exercise has no dependency on Git’s object format and is unsuitable for authentication.

## Try a two-byte checksum

Run `make` from the repository root, or compile directly with a C99 compiler.

```sh
gcc -Wall -std=c99 -o compute_hash compute_hash.c hash_functions.c
printf 'ABC' | ./compute_hash 2 0242
```

Use `printf` to avoid adding a newline. The output contains `02 42` followed by `2`, the number of matching bytes. Change the comparison to `0243` and the last line becomes `1`. Now try `CBA` with the original comparison.

## Interface

`compute_hash BLOCK_SIZE [COMPARISON_HASH]` reads standard input through
EOF. The default build accepts 1 through 1024 lanes. An optional comparison
must contain exactly two hexadecimal digits per lane without separators.
Invalid arguments produce a diagnostic on standard error and a failing
exit status. A mismatch is reported as a zero-based index on standard output
and is still a successful computation.

[compute_hash.c](compute_hash.c) parses the arguments and formats the
result. [hash_functions.c](hash_functions.c) contains the streaming loop
and comparison.
