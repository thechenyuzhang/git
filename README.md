# A byte-wise XOR checksum in C

How can you summarize an input stream with a fixed amount of memory?
This exercise folds bytes into a repeating set of lanes. Despite the
repository name, the program has no dependency on Git's object format.

## Try a two-byte checksum

Run `make` from the repository root, or compile directly with a C99 compiler.

```sh
gcc -Wall -std=c99 -o compute_hash compute_hash.c hash_functions.c
printf 'ABC' | ./compute_hash 2 0242
```

The first and third bytes share lane zero. In hexadecimal, `41 XOR 43`
gives `02`. The second byte occupies lane one by itself, so it remains
`42`. The program prints the two checksum bytes and then `2`, the number
of matching bytes before the first mismatch. Try `0243` instead and the
last line becomes `1`. Use `printf` to keep a trailing newline out of the
input.

## Interface

`compute_hash BLOCK_SIZE [COMPARISON_HASH]` reads standard input through
EOF. The default build accepts 1 through 1024 lanes. An optional comparison
must contain exactly two hexadecimal digits per lane without separators.
Invalid arguments produce a diagnostic on standard error and a failing
exit status. A mismatch is reported as a zero-based index on standard output
and is still a successful computation.

[compute_hash.c](compute_hash.c) parses the arguments and formats the
result. [hash_functions.c](hash_functions.c) contains the streaming loop
and comparison. Swapping two bytes in the same lane leaves the checksum
unchanged. This makes the exercise useful for understanding XOR, but
unsuitable for authenticating data.
