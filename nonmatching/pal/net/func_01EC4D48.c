/* cflags: @ee32-040921 -O2 -G0 */
/*
 * PAL near match. SIZE ours 172 / disc 168.
 *
 * A context reload and delayed failure branch remain after the second buffer initialization. The cleanup call has moved.
 * 3/4 checked references match at their offsets; 1 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EC4D48 nonmatching/pal/net/func_01EC4D48.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[8];
    s32 key;
    u8 pad0C[0x40];
    s32 first;
    s32 second;
    u8 low_buffer[0x18];
    u8 high_buffer[0x18];
} NetContext;

extern s32 func_01EA9550(s32 *memory, s64 size);
extern s32 func_01EA6C60(void *buffer, s32 count, s32 mode);
extern void func_01EC4DF0(u8 *context);

/* Allocates the context and initializes its two circular buffers. */
NetContext *func_01EC4D48(s32 key, s32 first, s32 second)
{
    union {
        s32 address;
        NetContext *context;
    } memory;

    NetContext *context; memory.address = 0;
    func_01EA9550(&memory.address, 0x2E0);
    context = memory.context; if (context != NULL) {
        context->key = key;
        if (func_01EA6C60(context->high_buffer, first, 0) == 0) {
            context = memory.context; context->first = first;
            if (func_01EA6C60(context->low_buffer, second, 0) == 0) {
                context = memory.context; context->second = second;
                return context;
            }
        }
    }
    func_01EC4DF0((u8 *)memory.context);
    return NULL;
}
