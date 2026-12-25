/* cflags: -mno-split-addresses */
#include "common.h"

// Computes a start/end pair into a 12-byte packet and copies that packet to the global D_001B8440.
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Type3;

typedef struct {
    u64 f0 __attribute__((packed));
    s32 f8;
} Type2;

extern Type2 D_001B8440;

/* Returns through `span` the free space of the download buffer and also copies that record to a
   global. Returns 1. */
s32 func_01F0C624(Type1 *sink, void *arg1, Type3 *span) {
    s32 used;
    s32 data;
    s32 capacity;

    used = sink->f14;
    data = sink->f8;
    capacity = sink->fC;
    span->f0 = data + used;
    span->f4 = capacity - used;
    D_001B8440 = *(Type2 *)span;
    return 1;
}
