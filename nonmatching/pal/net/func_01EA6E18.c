/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 20/164 (7 words differ).
 *
 * The availability result uses a different register and the used-count store is scheduled differently before the follow-up call.
 * 2/2 checked references match at their offsets; 0 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EA6E18 nonmatching/pal/net/func_01EA6E18.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0;
    u32 cursor;
    u32 capacity;
    u32 used;
    s32 f10;
    s32 f14;
} NetBuffer;

extern s32 func_01EA7248(s32 *buffer, s32 *available);
extern s32 func_01EA70B0(void *buffer, s32 flags);

/* Advances the circular cursor by the requested count when enough space exists. */
s32 func_01EA6E18(NetBuffer *buffer, u32 count)
{
    u32 available = 0;
    s32 result = 2;

    if (buffer != NULL) {
        if (count != 0) {
            result = func_01EA7248((s32 *)buffer, (s32 *)&available);
            if (result != 0) {
                return result;
            }
            if (available < count) {
                return 0xC8;
            }
            if (count < buffer->capacity - buffer->cursor) {
                buffer->cursor += count;
            } else {
                buffer->cursor = count - (buffer->capacity - buffer->cursor);
            }
            buffer->used += count;
            result = func_01EA70B0(buffer, 0);
            if (result != 0) {
                return result;
            }
        }
        result = 0;
    }
    return result;
}
