/* cflags: @ee29 -O2 -G0 */
#include "common.h"
typedef struct { s16 id; u8 count, start; s32 tag; u8 pad[28]; } Slot;
typedef struct { u8 pad[0x50]; Slot slots[8]; s32 other; u32 valid, bits; } State;
s32 func_L01_0056E200__pal(State *s, s32 i) {
    u32 mask;
    if (!s || i < 0 || i >= 8) return 1;
    if (s->slots[i].tag != -1)
        mask = 1u << s->slots[i].start;
    else if (s->slots[i].id != -1)
        mask = (1u << (s->slots[i].start + s->slots[i].count)) - (1u << s->slots[i].start);
    else return 1;
    if ((mask & s->valid) == mask) return (mask & s->bits) == mask;
    return 1;
}
