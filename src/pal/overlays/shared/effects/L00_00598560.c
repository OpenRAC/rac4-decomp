/* cflags: -G16 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[8];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type1;

typedef struct {
    u128 m[4];
    u8 pad40[0x40];
} Type2;

typedef struct {
    u128 *m;
    s32 *colors;
    void *tex;
} Type3;

typedef struct {
    u8 pad0[0x30];
    u8 f30;
    u8 f31;
    u8 f32;
} Type4;

u8 D_0021E284 = 0;
s32 D_0021E288 = 0;
Type2 *D_0021E28C = 0;
extern Type1 *D_002221AC;
extern Type3 D_00222350__pal;
extern u128 D_0022C710[];
extern u8 D_004B1210[];
extern Type4 scene_screen[];
extern void gs_set_texture(void *context, s32 texture);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern u32 func_L00_005AD6A8(u8 *p);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *p, s32 flags);
extern void func_L00_005AE9A0(u8 *p, u128 *m, s32 a2);
extern void func_L00_005AE7D0(u8 *p);

static inline u8 *entry(u8 *table, s32 i)
{
    return table + i * 0x20;
}

static inline void set_color(s32 color)
{
    D_00222350__pal.colors[0] = color;
    D_00222350__pal.colors[1] = color;
    D_00222350__pal.colors[2] = color;
    D_00222350__pal.colors[3] = color;
}

static inline void set_matrix(u128 *m)
{
    D_00222350__pal.m[0] = m[0];
    D_00222350__pal.m[1] = m[1];
    D_00222350__pal.m[2] = m[2];
    D_00222350__pal.m[3] = m[3];
}

// Draw the item `scene_screen` once with entry 0 of D_002221AC and the matrix D_0022C710, then once more per
// extra entry i with the i-th matrix of D_0021E28C: set texture and blend from the entry, fill the four colours
// with the entry colour (or func_L00_005AD6A8's), copy entry 5 (flag D_0021E284 set) or 3 of D_004B1210 into
// the context texture slot, load the matrix, flush, then draw the optional parts. Clears D_0021E284.
void func_L00_00598560(void)
{
    s32 i;

    gs_set_texture(&D_00222350__pal, D_002221AC[0].f8);
    gs_set_blend_mode(&D_00222350__pal, D_002221AC[0].f10, 1, 1);
    if (D_002221AC[0].fC != 0) {
        set_color(D_002221AC[0].fC);
    } else {
        set_color(func_L00_005AD6A8((u8 *)scene_screen));
    }
    if (D_0021E284 != 0) {
        copy_aligned(D_00222350__pal.tex, entry(D_004B1210, 5), 0x20);
    } else {
        copy_aligned(D_00222350__pal.tex, entry(D_004B1210, 3), 0x20);
    }
    set_matrix(D_0022C710);
    draw_buffers_submit_quad(&D_00222350__pal, 1);
    if (scene_screen[0].f32 != 0) {
        func_L00_005AE9A0((u8 *)scene_screen, D_0022C710, 0);
    }
    if (scene_screen[0].f30 != 0) {
        set_matrix(D_0022C710);
        func_L00_005AE7D0((u8 *)scene_screen);
    }
    if (D_0021E288 > 1) {
        for (i = 1; i < D_0021E288; i++) {
            gs_set_texture(&D_00222350__pal, D_002221AC[i].f8);
            gs_set_blend_mode(&D_00222350__pal, D_002221AC[i].f10, 1, 1);
            if (D_002221AC[i].fC != 0) {
                set_color(D_002221AC[i].fC);
            } else {
                set_color(func_L00_005AD6A8((u8 *)scene_screen));
            }
            if (D_0021E284 != 0) {
                copy_aligned(D_00222350__pal.tex, entry(D_004B1210, 5), 0x20);
            } else {
                copy_aligned(D_00222350__pal.tex, entry(D_004B1210, 3), 0x20);
            }
            set_matrix(D_0021E28C[i].m);
            draw_buffers_submit_quad(&D_00222350__pal, 1);
            if (scene_screen[0].f32 != 0) {
                func_L00_005AE9A0((u8 *)scene_screen, D_0021E28C[i].m, 0);
            }
            if (scene_screen[0].f30 != 0) {
                set_matrix(D_0021E28C[i].m);
                func_L00_005AE7D0((u8 *)scene_screen);
            }
        }
    }
    D_0021E284 = 0;
}
