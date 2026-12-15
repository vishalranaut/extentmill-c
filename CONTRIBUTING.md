# Contributing

Run `bash verify.sh` before proposing changes. Include a minimal reproducer for each behavioral fix. Update [checks.c](checks.c) and describe the effect on memory use and running time.

A fixed-capacity educational allocator for 4096 bytes. Metadata lives outside the payload. Handles are integer offsets and may be reused after release. The caller owns synchronization.
