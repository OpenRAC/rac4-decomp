/* Not matching yet: SIZE ours 292 / disc 316. HUD bank loop saves fewer registers and schedules the offset update differently.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_0045E9C8 nonmatching/game/func_0045E9C8.c --diff
 */
#include "common.h"

typedef struct {
    u32 address;
    u16 offset;
    u8 width, height;
} HudEntry;

typedef struct {
    u8 pad0[12];
    s32 *header;
    u8 pad10[8];
    HudEntry *table;
} HudState;

extern HudState D_0023F430[];
extern s32 D_001DFD38;
extern u32 D_0021EEF0;
extern void func_0045E860(s32, u32);
extern void func_0045F200(s32, s32, s32, s32, s32, s32);

/* Write texture entries for one HUD bank and advance the texture offset. */
void func_0045E9C8(s32 bank, u32 address, s32 flags)
{
    s32 offset, i, limit;
    HudState *hud = D_0023F430;

    if (!hud->header[bank + 0x74 / 4]) {
        func_0045E860(0, address);
    }
    offset = D_001DFD38;
    i = bank ? hud->header[bank - 1 + 0x34 / 4] : 0;
    limit = hud->header[bank + 0x34 / 4];
    for (; i < limit; ++i) {
        s32 index = offset >> 8;
        s32 width = hud->table[i].width;
        s32 height = hud->table[i].height;
        s32 size = 1 << (width + height);
        func_0045F200(hud->table[i].address, index, 27, width, height, flags);
        offset += size * 4;
        hud->table[i].offset = index;
        D_0021EEF0 = offset;
    }
}
