#include "common.h"

typedef struct {
    u8 pad0[10];
    s16 state;
} Entry;

/* Acknowledge a pending entry when the callback succeeds. */
void func_0048A748(s32 ok, u64 context)
{
    Entry *entry = (Entry *)(u32)context;

    if (entry && ok && entry->state == 2) {
        entry->state = 3;
    }
}
