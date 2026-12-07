#include "common.h"

typedef struct { u8 pad0[0xA]; s16 unk0A; u8 pad1[0x10]; s32 unk1C; u8 pad2[0x60]; } Entry;
extern Entry D_001D24C0[];
/* Searches 0x34 entries of 0x80 bytes for one matching arg0 (and arg1 if nonzero). */
s32 func_L01_00626740(s32 arg0, s32 arg1) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 0x34; i++) {
        Entry *e = &D_001D24C0[i];

        if (arg1 != 0 && arg1 != e->unk1C) {
            continue;
        }
        if (arg0 == e->unk0A) {
            found = 1;
            break;
        }
    }
    return found;
}
