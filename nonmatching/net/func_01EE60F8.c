/* Not matching yet: BYTES 226/348 (81 words differ) (tools/try_func.py func_01EE60F8 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -fno-strength-reduce */
#include "common.h"
typedef struct { s32 w[0x268 / 4]; } Msg;
typedef struct {
    Msg slots[2];
    s32 count;
    s8 used[2];
} Queue;
typedef struct { u8 pad[0x3538]; Queue queue; } Owner;
extern void *func_0011A518(void *, s32, u32);

/* Hands out the first queued message, keeping the caller's own sequence word, and frees its slot. */
void func_01EE60F8(Owner *owner, Msg *out)
{
    Queue *q = &owner->queue;
    s32 i;
    s32 keep[1];

    for (i = 0; i < 2; i++) {
        if (q->used[i]) {
            keep[0] = out->w[0x264 / 4];
            *out = q->slots[i];
            out->w[0x264 / 4] = keep[0];
            func_0011A518(&q->slots[i], 0, sizeof(Msg));
            q->used[i] = 0;
            { s32 *count = &q->count;
            (*count)--; }
            break;
        }
    }
}
