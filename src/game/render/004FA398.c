#include "common.h"

#include "pal/command_buffer.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x44];
    f32 f44;
    f32 f48;
} Type328A40;

extern Type328A40 D_00328A40;
extern s32 D_0021DEDC;
extern s32 D_0021DEE8;
extern s32 D_0021DEF0;
extern s32 D_0021DEF4;
extern s32 D_0021DF2C;
extern u8 D_00003E90;

void vif_draw_indexed_rect(PalCommandCursor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_004F9770(PalCommandCursor *, s32 *, s32, s32, s32, s32, s32, s32, s32);
void vif_scale_texture_to_target(s32, s32, s32, s32, s32, s32, s32, s32);
void func_004F7AE8(s32, s32, s32, s32);
void func_004F7B10(s32, s32, s32, s32);
void func_004F6960(PalCommandCursor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vif_blur_four_samples(PalCommandCursor *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                   s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Write a 10-doubleword packet, then run the passes over the D_0021DEE8, D_0021DEF4, D_0021DEF0 and D_0021DEDC buffers. */
void func_004FA398(PalCommandCursor *p, s32 *n) {
    u64 **q = &p->pairs;
    s32 y = (s32)(D_00328A40.f44 * 256.0f) << 4;
    s32 x = (s32)(D_00328A40.f48 * 256.0f) << 4;

    vif_draw_indexed_rect(p, n, D_0021DEE8, 0x100, 0x100, 0, 0, y, x, 0xFFFFFF, D_0021DF2C);
    func_004F9770(p, n, D_0021DEE8, 0x100, 0x100, 0, 0, y, x);
    *(*q)++ = (u64)(*n | 0x64068000) << 32;
    *(*q)++ = 0x1000000000008005ULL;
    *(*q)++ = 0xA0000000A0ULL;
    *(*q)++ = 0x100000000ULL;
    *(*q)++ = 0x60;
    *(*q)++ = 5;
    *(*q)++ = 0x30802;
    *(*q)++ = 0x154F190E00000000ULL | (u32)(*n | 0x72068000);
    *(*q)++ = ((u64)(((s32)&D_00003E90 >> 3) | 0x14000000) << 32) | 0x4809;
    *(*q)++ = 0;
    *n += 6;
    vif_scale_texture_to_target((s32)p, (s32)n, D_0021DEE8, 0x100, 0x100, D_0021DEF4, 0x80, 0x80);
    func_004F7AE8((s32)p, (s32)n, D_0021DEF4, D_0021DEF0);
    vif_scale_texture_to_target((s32)p, (s32)n, D_0021DEF0, 0x80, 0x80, D_0021DEF4, 0x40, 0x40);
    func_004F7B10((s32)p, (s32)n, D_0021DEF4, D_0021DEF0);
    func_004F7B10((s32)p, (s32)n, D_0021DEF4, D_0021DEF0);
    func_004F7B10((s32)p, (s32)n, D_0021DEF4, D_0021DEF0);
    func_004F6960(p, n, D_0021DEF0, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    func_004F6960(p, n, D_0021DEDC, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    vif_blur_four_samples(p, n, D_0021DEF4, 0x40, 0x40, 1, 6, 6, D_0021DEF0, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0,
                  0, 0, 0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
    vif_blur_four_samples(p, n, D_0021DEF0, 0x40, 0x40, 1, 6, 6, D_0021DEDC, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0,
                  0, 0, 0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
}
