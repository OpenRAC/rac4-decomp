/* Not matching yet. SIZE ours 460 / disc 500.
 * Reproduce with
 * python tools/check_func.py --version pal func_0048B778 nonmatching/pal/game/func_0048B778.c --diff
 */
#include "common.h"

extern u8 D_00171DB8[];
extern u8 D_001C20C0[];
extern u32 D_001C30F0[];
extern u32 D_001CFB80[];
extern u32 D_001CFB84[];

/* Select the sound bank and return its primary and optional secondary entries. */
void func_0048B778(void *manager, s32 index, u32 kind, u32 *primary, u32 *secondary, void *workspace)
{
    u32 offset;
    s32 kind_index;
    u8 *bank;

    *primary = 0;
    *secondary = 0;

    switch (kind) {
    case 2:
        kind_index = D_00171DB8[0xBD];
        kind_index = kind_index == 0 ? kind_index : kind_index - 1;
        bank = (u8 *)D_001C30F0;
        offset = *(u32 *)(bank + kind_index * 0x20D0 + index * 4);
        if (offset != 0)
            *primary = *(u32 *)(bank - 0x45C) + offset;
        break;
    case 0:
        kind_index = D_00171DB8[0xBD];
        kind_index = kind_index == 0 ? kind_index : kind_index - 1;
        bank = D_001C20C0 + 0x8000;
        offset = *(u32 *)(bank + 0x5820 + (index + kind_index) * 8);
        if (offset != 0) {
            *primary = *(u32 *)(bank + 0x581C) + offset;
        }
        return;
    case 3:
        kind_index = D_00171DB8[0xBD];
        offset = *(u32 *)((u8 *)D_001CFB80 + index * 0x14C + kind_index * 8);
        if (offset != 0) {
            bank = D_001C20C0 + 0x8000;
            *primary = *(u32 *)(bank + 0x5ABC) + offset;
            kind_index = D_00171DB8[0xBD];
            offset = *(u32 *)((u8 *)D_001CFB84 + index * 0x14C + kind_index * 8);
            if (offset != 0)
                *secondary = *(u32 *)(bank + 0x5ABC) + offset;
        }
        break;
    case 4:
        bank = D_001C20C0 + 0x8000;
        offset = *(u32 *)(bank + 0x5820 + index * 8);
        if (offset != 0) {
            *primary = *(u32 *)(bank + 0x581C) + offset;
        }
        return;
    case 1:
        kind_index = D_00171DB8[0xBD];
        kind_index = kind_index == 0 ? kind_index : kind_index - 1;
        offset = *(u32 *)(D_001C20C0 + 0xBD8 + (index + kind_index) * 4);
        if (offset != 0)
            *primary = *(u32 *)(D_001C20C0 + 0xBD4) + offset;
        break;
    case 6:
        bank = D_001C20C0 + 0xFD0;
        offset = *(u32 *)(bank + index * 8);
        if (offset != 0)
            *primary = *(u32 *)(D_001C20C0 + 0xBD4) + offset;
        index++;
        offset = *(u32 *)(bank + index * 8);
        if (offset != 0) {
            *secondary = *(u32 *)(D_001C20C0 + 0xBD4) + offset;
        }
        break;
    case 5:
    default:
        break;
    }
}
