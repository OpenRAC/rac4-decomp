#include "vu0.h"
#include "pal/object_callback.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"

typedef struct {
    u8 pad00[8];
    s32 texture;
    u32 color;
    s32 blend;
} Material;

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    void *model;
    void *matrices;
    void *data;
    void *extra;
    u8 flags;
    u8 flash;
    u8 pad12[2];
    f32 scale;
    s32 count;
} DrawState;

/* Default amplitude, base alpha, grey, UV scale and flash settings. */
s32 D_0021E2B8 = 70;
s32 D_0021E2BC = 20;
s32 D_0021E2C0 = 80;
s32 D_0021E2C4 = 3;
s32 D_0021E2C8 = 64;
s32 D_0021E2CC = 128;
s32 D_0021E2D0 = 255;

extern Material *D_L00_002221B0;
/* Consecutive matrix, color and UV slots of the draw context. */
extern vu0_q *D_L00_00222350;
extern s32 *quad_colors;
extern f32 *D_L00_00222358;
extern DrawState D_0022C790[];
extern s32 D_0023BF74[];
extern vu0_q D_0022C750[4];
extern u8 D_004B1210[];
extern void func_0044DBE0(void *context, s32 texture);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void func_0044E158(void *context, s32 flags);
extern s32 func_00472E40(s32 limit);
extern f32 func_00472EB8(f32 low, f32 high);
extern f32 func_004543B8(f32 angle);
extern f32 math_sin(f32 angle);

/* Draw a quad with a varying alpha and a random offset into one of eight UV patterns. */
void func_L00_00598978(void *object)
{
    u32 rgba;
    s32 base, amp, grey;
    u32 color;
    f32 level, scale, u0, v0;
    TexCoord *src;
    s32 i, j;

    (void)object;
    func_0044DBE0(&D_L00_00222350, D_L00_002221B0->texture);
    gs_set_blend_mode(&D_L00_00222350, D_L00_002221B0->blend, 1, 1);
    rgba = D_L00_002221B0->color;
    if (rgba != 0) {
        amp = rgba >> 24;
        base = (rgba >> 16) & 0xFF;
        grey = rgba & 0xFF;
    } else {
        amp = D_0021E2B8;
        base = D_0021E2BC;
        grey = D_0021E2C0;
    }
    if (D_0022C790[0].flash) {
        color = ((u32)(D_0021E2C8 + func_00472E40(D_0021E2CC)) << 24)
              | (D_0021E2D0 << 16) | (D_0021E2D0 << 8) | D_0021E2D0;
    } else {
        level = math_sin(func_004543B8(D_0023BF74[0] * 0.0174532924f));
        level = amp * fabs_asm(level) + base;
        color = ((u32)((s32)level + func_00472E40(base)) << 24)
              | (grey << 16) | (grey << 8) | grey;
    }
    quad_colors[0] = color;
    quad_colors[1] = color;
    quad_colors[2] = color;
    quad_colors[3] = color;

    scale = D_0021E2C4;
    u0 = func_00472EB8(0.0f, 1.0f);
    v0 = func_00472EB8(0.0f, 1.0f);
    src = (TexCoord *)(D_004B1210 + func_00472E40(8) * 0x20);
    for (i = 0; i < 4; i++) {
        D_L00_00222358[i * 2] = src->u * scale + u0;
        D_L00_00222358[i * 2 + 1] = src->v * scale + v0;
        src++;
    }
    for (j = 0; j < 4; j++)
        D_L00_00222350[j] = D_0022C750[j];

    func_0044E158(&D_L00_00222350, 1);
}
