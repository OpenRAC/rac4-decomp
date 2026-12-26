#include "common.h"
#include "names/levels.h"

extern s32 moby_list_count(void *);
extern s32 spawn_wave_is_finished(void *);

// Return 1 when the owner is null or idle: its +0x3E1 byte is set, +0 is zero,
// +2 is not positive, every node of the +0x3F0 list (next at +0x1AC) passes
// `spawn_wave_is_finished` and `moby_list_count` on +0xD0 is below 1. Otherwise 0.
s32 encounter_is_finished(u8 *owner) {
    u8 *node;

    if (owner == 0) {
        return 1;
    }
    if (*(u8 *)(owner + 0x3E1) == 0) {
        return 0;
    }
    if (owner[0] != 0) {
        return 0;
    }
    if (*(s16 *)(owner + 2) > 0) {
        return 0;
    }
    node = *(u8 **)(owner + 0x3F0);
    while (node != 0) {
        if (spawn_wave_is_finished(node) == 0) {
            return 0;
        }
        node = *(u8 **)(node + 0x1AC);
    }
    return moby_list_count(owner + 0xD0) < 1;
}
