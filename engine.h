#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
enum { CAP = 4096 };
typedef struct {
  int tag[CAP], next[CAP], prev[CAP], bins[8];
  bool live[CAP];
  unsigned char bytes[CAP];
} Arena;
void init(Arena *);
int reserve(Arena *, int);
bool release(Arena *, int);
bool valid(const Arena *);
