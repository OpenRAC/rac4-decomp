/* NTSC-U: MATCH (84 bytes; native US).
 * The global relocation agrees. The legacy overlay catalogue cuts this function at
 * 68 bytes, before two return paths, so the legacy audit cannot accept it yet.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_005DA580 nonmatching/l00_multiplayer_menu/func_L00_005DA580.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[0xD4 - 0x28];
} Type1;

typedef struct {
    Type1 entries[2];
    u8 pad1A8[8];
    s32 index;
    u8 pad1B4[0x10];
    s32 f1C4;
    s32 f1C8;
    s32 f1CC;
    s32 f1D0;
    s32 f1D4;
} Type2;

extern Type2 D_00171948;

/* Return the selected entry's value when the state permits it. */
s32 func_L00_005DA580(s32 unused) {
    Type2 *state = &D_00171948;
    if (state->f1C4 < 3) {
        if (state->f1CC < 0) {
            if (state->f1D4 == 0) {
                Type1 *entry = state->entries;
                entry += state->index;
                return entry->f24;
            }
            return 0;
        }
    }
    return -1;
}
