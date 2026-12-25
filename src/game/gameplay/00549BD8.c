#include "common.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x2A];
    s16 flags;
} Entry;

extern s32 omega_mod_bits[];

/* Whether an entry has the flag of a kind from 1 to 8; no other kind has one. */
s32 func_00549BD8(Entry *obj, s32 kind) {
    if ((u32)(kind - 1) >= 8) {
        return 0;
    }
    return (obj->flags & omega_mod_bits[kind]) != 0;
}
