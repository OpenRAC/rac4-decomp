/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 D_001DFCF0[];
extern s32 vram_alloc_ptr;
extern u64 D_0021EB60;
extern u64 D_0021EB68;
extern s32 D_0021EB70;
extern u8 D_0020D280[], D_0020DA80[];
extern s32 D_00221244;
extern u8 *display_list_cursor;
s32 D_002209E4 = 256;
s32 D_002209E8 = 256;
s32 D_002209EC = 8;
s32 D_002209F0 = 8;
s32 D_00220A24 = 0;
s32 D_00220A28 = 0;

/* Resolve a special texture id, queuing a render target update if requested. */
u64 func_004FB4E0(s32 id)
{
    s32 upload = 0;
    u32 base = 0;
    s32 width = 0;
    s32 format = 0;
    u8 *table = 0;
    u64 tex = 0;
    s32 stride = 0;
    s32 bytes = 0;
    u64 *p;
    s32 index;

    switch (id) {
    case -5:
        tex = (u64)(D_001DFCF0[2] >> 8) | 0x27020000 | 0x640000000ULL;
        break;
    case -8:
        tex = (u64)(D_001DFCF0[1] >> 8) | 0x25B20000 | 0x640000000ULL |
              ((u64)D_0021EB70 << 37) | (1ULL << 61);
        break;
    case -7:
        tex = (u64)(D_001DFCF0[0] >> 8) | 0x24020000 | 0x640000000ULL;
        break;
    case -6:
        tex = (u64)(D_001DFCF0[1] >> 8) | 0x24020000 | 0x640000000ULL;
        break;
    case -2:
    case -1:
        if (!D_0021EB60) {
            base = (vram_alloc_ptr + 0x1FFF) & ~0x1FFF;
            vram_alloc_ptr = base + D_002209E4 * D_002209E8 * 2;
        } else if (id == -1) {
            tex = D_0021EB60;
            break;
        } else {
            base = (s32)(D_0021EB60 & 0x3FFF) << 8;
        }
        width = D_002209E4 >> 6;
        format = 2;
        table = D_0020D280;
        stride = 0x200;
        bytes = D_00220A24;
        upload = 1;
        D_0021EB60 = (u64)(base >> 8) | ((u64)width << 14) | ((u64)format << 20) |
              ((u64)D_002209EC << 26) | ((u64)D_002209F0 << 30) | (1ULL << 34);
        tex = D_0021EB60;
        break;
    case -4:
    case -3:
        if (!D_0021EB68) {
            base = (vram_alloc_ptr + 0x1FFF) & ~0x1FFF;
            vram_alloc_ptr = base + 0x2000;
        } else if (id == -3) {
            tex = D_0021EB68;
            break;
        } else {
            base = (s32)(D_0021EB68 & 0x3FFF) << 8;
        }
        width = 1;
        format = 2;
        D_0021EB68 = (u64)(base >> 8) | ((u64)width << 14) | ((u64)format << 20) |
              ((u64)6 << 26) | ((u64)6 << 30) | (1ULL << 34);
        tex = D_0021EB68;
        table = D_0020DA80;
        stride = 0x200;
        bytes = D_00220A28;
        upload = 1;
        break;
    }
    if (upload) {
        ((u32 *)display_list_cursor)[0] = 0x10000003;
        ((u32 *)display_list_cursor)[1] = 0;
        ((u32 *)display_list_cursor)[2] = 0;
        ((u32 *)display_list_cursor)[3] = 0x50000003;
        display_list_cursor += 16;
        p = (u64 *)display_list_cursor;
        p[0] = 0x1000000000008002ULL;
        p[1] = 0xE;
        p[2] = (u64)(D_001DFCF0[1] >> 8) | 0x24020000 | 0x240000000ULL;
        p[3] = 7;
        p[4] = (u64)(base >> 13) | ((u64)width << 16) | ((u64)format << 24);
        p[5] = 0x4D;
        index = D_00221244;
        display_list_cursor += 0x30;
        ((u32 *)display_list_cursor)[0] = 0x30000000 | (bytes >> 4);
        ((u32 *)display_list_cursor)[1] = (u32)(table + index * stride);
        ((u32 *)display_list_cursor)[2] = 0;
        ((u32 *)display_list_cursor)[3] = 0x50000000 | (bytes >> 4);
        display_list_cursor += 16;
    }
    return tex;
}
