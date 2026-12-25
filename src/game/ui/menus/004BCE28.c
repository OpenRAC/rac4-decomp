#include "common.h"
#include "names/game.h"

extern s32 gui_context_current(void);
extern u8 D_30A6F0[];

// Finds the 0x18-byte entry for the value from `gui_context_current` in block D_30A6F0 and returns whether its state word is not 1.
s32 func_004BCE28(s32 index) {
    s32 i;
    u8 *list;
    u8 *base;
    u8 *entry;

    i = index;
    base = (u8 *)(gui_context_current() * 0x534 + (s32)D_30A6F0);
    list = base + 0x4C8;
    if (i >= 0) {
        entry = *(u8 **)(list + 0x34) + i * 0x18;
    } else {
        i = *(s32 *)(list + 0x54);
        if (i < 0) {
            entry = 0;
        } else {
            entry = *(u8 **)(list + 0x34) + i * 0x18;
        }
    }
    return *(s32 *)(*(u8 **)(entry + 8) + 8) != 1;
}
