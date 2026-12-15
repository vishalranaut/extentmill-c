# Memory management

## Goal

Control fragmentation under mixed lifetimes.

## Decision

Treat a caller-owned byte arena as contiguous extents. Mark each free block at both boundaries, search eight segregated lists for a fitting candidate, split oversized blocks and merge adjacent free neighbors in constant time. The consistency pass validates boundary pairs, list membership and maximal coalescing.

## Constraints

A fixed-capacity educational allocator for 4096 bytes. Metadata lives outside the payload. Handles are integer offsets and may be reused after release. The caller owns synchronization.

## Verification

Check boundary tags and free lists throughout 6,000 deterministic allocation and release operations. Run [the checks](../checks.c) with `bash verify.sh`. The optional `bash benchmark.sh` measures the full verification cycle, including tool startup and compilation where applicable.
