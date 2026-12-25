#include "common.h"
#include "names/level_01.h"
typedef struct { s32 a; s32 b; s8 c; } E3;
extern s32 draw_queue_count;
extern E3 draw_queue[];
/* Appends a callback, its moby and a byte to the queue of up to 32 entries; the callbacks are
   probably draws run later in the frame. Returns 0 when it is full. */
s32 func_L01_00573C00(s32 callback, s32 moby, s32 arg)
{
    s32 i = draw_queue_count;
    E3 *e;
    if (i >= 0x20) {
        return 0;
    }
    e = &draw_queue[i];
    draw_queue_count = i + 1;
    e->a = callback;
    e->b = moby;
    e->c = arg;
    return 1;
}
