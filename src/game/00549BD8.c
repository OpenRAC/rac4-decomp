#include "common.h"

typedef struct {
    u8 pad0[0x2A];
    s16 flags;
} Entry;

extern s32 D_003DDAB0[];

/* Whether an entry has the flag of a kind from 1 to 8; no other kind has one. */
s32 func_00549BD8(Entry *obj, s32 kind) {
    if ((u32)(kind - 1) >= 8) {
        return 0;
    }
    return (obj->flags & D_003DDAB0[kind]) != 0;
}
