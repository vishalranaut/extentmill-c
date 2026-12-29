#include "engine.h"
#include <string.h>
static int group(int n) {
  int b = 0;
  while (n > 1 && b < 7) {
    n /= 2;
    b++;
  }
  return b;
}
static void put(Arena *a, int k, int n) {
  int b = group(n), head = a->bins[b];
  a->tag[k] = a->tag[k + n - 1] = n;
  a->prev[k] = -1;
  a->next[k] = head;
  if (head >= 0)
    a->prev[head] = k;
  a->bins[b] = k;
}
static void unlink_free(Arena *a, int k) {
  int p = a->prev[k], q = a->next[k];
  if (p >= 0)
    a->next[p] = q;
  else
    a->bins[group(a->tag[k])] = q;
  if (q >= 0)
    a->prev[q] = p;
}
void init(Arena *a) {
  memset(a, 0, sizeof *a);
  for (int b = 0; b < 8; b++)
    a->bins[b] = -1;
  put(a, 0, CAP);
}
int reserve(Arena *a, int n) {
  if (n <= 0 || n > CAP)
    return -1;
  for (int b = group(n); b < 8; b++)
    for (int i = a->bins[b]; i >= 0; i = a->next[i]) {
      int size = a->tag[i];
      if (size < n)
        continue;
      unlink_free(a, i);
      if (size > n)
        put(a, i + n, size - n);
      a->tag[i] = a->tag[i + n - 1] = -n;
      a->live[i] = true;
      return i;
    }
  return -1;
}
bool release(Arena *a, int k) {
  if (k < 0 || k >= CAP || !a->live[k])
    return false;
  a->live[k] = false;
  int n = -a->tag[k];
  if (k + n < CAP && a->tag[k + n] > 0) {
    int r = k + n;
    unlink_free(a, r);
    n += a->tag[r];
  }
  if (k > 0 && a->tag[k - 1] > 0) {
    int l = a->tag[k - 1];
    k -= l;
    unlink_free(a, k);
    n += l;
  }
  put(a, k, n);
  return true;
}
bool valid(const Arena *a) {
  bool marks[CAP] = {0};
  int count = 0;
  for (int b = 0; b < 8; b++) {
    int p = -1;
    for (int k = a->bins[b]; k != -1; k = a->next[k]) {
      if (k < 0 || k >= CAP || marks[k] || a->prev[k] != p ||
          group(a->tag[k]) != b)
        return false;
      marks[k] = true;
      p = k;
      count++;
    }
  }
  bool prior = false;
  for (int i = 0; i < CAP;) {
    int tag = a->tag[i];
    if (!tag || tag > CAP || tag < -CAP)
      return false;
    int n = tag > 0 ? tag : -tag;
    if (n > CAP - i || a->tag[i + n - 1] != tag || a->live[i] != (tag < 0) ||
        marks[i] != (tag > 0) || (prior && tag > 0))
      return false;
    // Only an allocated extent's first byte can be a live handle.
    for (int j = i + 1; j < i + n; j++)
      if (a->live[j])
        return false;
    prior = tag > 0;
    if (prior)
      count--;
    i += n;
  }
  return count == 0;
}
