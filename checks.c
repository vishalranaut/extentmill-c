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
  a.live[1] = true;
  assert(!valid(&a));
  init(&a);
  a.next[0] = -2;
  assert(!valid(&a));
  init(&a);
  a.bins[0] = -2;
  assert(!valid(&a));
  return 0;
}
