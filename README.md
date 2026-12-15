# extentmill-c

Control fragmentation under mixed lifetimes.

Treat a caller-owned byte arena as contiguous extents. Mark each free block at both boundaries, search eight segregated lists for a fitting candidate, split oversized blocks and merge adjacent free neighbors in constant time. The consistency pass validates boundary pairs, list membership and maximal coalescing.

## Run the checks

Use GCC with C17 on Linux with address and undefined behavior sanitizers. From the repository root run the same checks as CI.

```sh
bash verify.sh
```

## Executable example

[Source](engine.c) · [Full test suite](checks.c) · [Design decision](docs/design.md)

Check boundary tags and free lists throughout 6,000 deterministic allocation and release operations. The following example is the full contents of `checks.c`.

```c
#include "engine.h"
#include <assert.h>
#include <string.h>
int main() {
  Arena a;
  init(&a);
  int slots[127];
  for (int i = 0; i < 127; i++)
    slots[i] = -1;
  unsigned x = 5;
  for (int i = 0; i < 6000; i++) {
    x = x * 1664525u + 1013904223u;
    int j = x % 127;
    if (slots[j] >= 0) {
      assert(release(&a, slots[j]));
      assert(!release(&a, slots[j]));
      slots[j] = -1;
    } else {
      int n = (x >> 9) % 120 + 1;
      slots[j] = reserve(&a, n);
      if (slots[j] >= 0)
        memset(a.bytes + slots[j], j, n);
    }
    assert(valid(&a));
  }
  for (int i = 0; i < 127; i++)
    if (slots[i] >= 0)
      assert(release(&a, slots[i]));
  assert(reserve(&a, CAP) == 0);
  assert(reserve(&a, 1) == -1);
  assert(valid(&a));
  return 0;
}
```

## Limits

A fixed-capacity educational allocator for 4096 bytes. Metadata lives outside the payload. Handles are integer offsets and may be reused after release. The caller owns synchronization.

## Further work

Compare placement strategies. See [contribution notes](CONTRIBUTING.md) and [license](LICENSE).
