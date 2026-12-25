#include "common.h"
#include "vu0.h"
#include "pal/command_buffer.h"
#include "names/pal/game.h"

typedef struct {
    char pad[0x34];
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    f32 f44;
    f32 f48;
} Config;

extern s32 D_0021DF5C;
extern s32 D_0021DF60;
extern s32 D_0021DF6C;
extern s32 D_0021DF70;
extern Config D_00328A40;
extern s32 D_00003E90;

s32 D_00220A60__pal = 0x80;
s32 D_00220A64__pal = 0x80;
s32 D_00220A68__pal = 0x80;
s32 D_00220A6C__pal = 0x80;

extern void vif_add_textured_rect_strips(PalCommandCursor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Takes the log2 of D_0021DF5C and D_0021DF60 with plzcw, emits a GIF packet built from D_0021DF6C, D_0021DF70
 * and the four values D_00220A60__pal..D_00220A6C__pal, adds 7 to *n and calls `vif_add_textured_rect_strips` with fields of
 * D_00328A40. */
void func_004FB180(PalCommandCursor *p, s32 *n)
{
    u64 **q = &p->pairs;
    s32 log_w;
    s32 log_h;

    *(*q)++ = (u64)(*n | 0x64078000) << 32;
    *(*q)++ = 0x118B400000008006ULL;
    if (D_0021DF5C & (D_0021DF5C - 1)) {
        log_w = 31 - plzcw_asm(D_0021DF5C);
    } else {
        log_w = 30 - plzcw_asm(D_0021DF5C);
    }
    if (D_0021DF60 & (D_0021DF60 - 1)) {
        log_h = 31 - plzcw_asm(D_0021DF60);
    } else {
        log_h = 30 - plzcw_asm(D_0021DF60);
    }
    *(*q)++ = (u64)(D_0021DF6C >> 8) | ((u64)(D_0021DF5C >> 6) << 14) | ((u64)log_w << 26) | ((u64)log_h << 30) |
              ((u64)1 << 34);
    *(*q)++ = (D_0021DF70 >> 13) | 0x40000;
    *(*q)++ = 0xFF000000FF0000ULL;
    *(*q)++ = 0x30802;
    *(*q)++ = 0x8000000088ULL;
    *(*q)++ = D_00220A60__pal | ((u64)D_00220A64__pal << 8) | ((u64)D_00220A68__pal << 16) |
              ((u64)D_00220A6C__pal << 24);
    *(*q)++ = (u32)(*n | 0x72078000) | 0x414D070E00000000ULL;
    *(*q)++ = ((u64)(u32)(((s32)&D_00003E90 >> 3) | 0x14000000) << 32) | 0x14348;
    *n += 7;
    vif_add_textured_rect_strips(p, n, 0x98, 0x98, D_00328A40.f34 << 4, D_00328A40.f38 << 4,
                  ((s32)(D_00328A40.f44 * 256.0f) << 4) + 0x98, ((s32)(D_00328A40.f48 * 256.0f) << 4) + 0x98,
                  D_00328A40.f3C << 4, D_00328A40.f40 << 4, 0);
}
