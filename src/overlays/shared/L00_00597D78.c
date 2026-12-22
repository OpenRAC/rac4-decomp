#include "common.h"
#include "vu0.h"
typedef struct PalObjectCallbackNode PalObjectCallbackNode;
typedef void (*PalObjectCallback)(void *object);

void func_004493E8(PalObjectCallbackNode **head, PalObjectCallback callback, void *object);
void func_L00_00449A28(PalObjectCallbackNode **head, PalObjectCallback callback, void *object);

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
s32 D_0021E238 = 70;
s32 D_0021E23C = 20;
s32 D_0021E240 = 80;
s32 D_0021E244 = 3;
s32 D_0021E248 = 64;
s32 D_0021E24C = 128;
s32 D_0021E250 = 255;

extern Material *D_L00_002220B0;
/* Consecutive matrix, color and UV slots of the draw context. */
extern vu0_q *D_L00_00222250;
extern s32 *D_L00_00222254;
extern f32 *D_L00_00222258;
extern DrawState D_0022C690[];
extern s32 D_0023BE74[];
extern vu0_q D_0022C650[4];
extern u8 D_004B1210[];
extern void func_0044D538(void *context, s32 texture);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044DAB0(void *context, s32 flags);
extern s32 func_00472560(s32 limit);
extern f32 func_004725D8(f32 low, f32 high);
extern f32 func_00453BA0(f32 angle);
extern f32 func_00453940(f32 angle);

/* Draw a quad with a varying alpha and a random offset into one of eight UV patterns. */
void func_L00_00597D78(void *object)
{
    u32 rgba;
    s32 base, amp, grey;
    u32 color;
    f32 level, scale, u0, v0;
    TexCoord *src;
    s32 i, j;

    (void)object;
    func_0044D538(&D_L00_00222250, D_L00_002220B0->texture);
    func_0044D2B8(&D_L00_00222250, D_L00_002220B0->blend, 1, 1);
    rgba = D_L00_002220B0->color;
    if (rgba != 0) {
        amp = rgba >> 24;
        base = (rgba >> 16) & 0xFF;
        grey = rgba & 0xFF;
    } else {
        amp = D_0021E238;
        base = D_0021E23C;
        grey = D_0021E240;
    }
    if (D_0022C690[0].flash) {
        color = ((u32)(D_0021E248 + func_00472560(D_0021E24C)) << 24)
              | (D_0021E250 << 16) | (D_0021E250 << 8) | D_0021E250;
    } else {
        level = func_00453940(func_00453BA0(D_0023BE74[0] * 0.0174532924f));
        level = amp * fabs_asm(level) + base;
        color = ((u32)((s32)level + func_00472560(base)) << 24)
              | (grey << 16) | (grey << 8) | grey;
    }
    D_L00_00222254[0] = color;
    D_L00_00222254[1] = color;
    D_L00_00222254[2] = color;
    D_L00_00222254[3] = color;

    scale = D_0021E244;
    u0 = func_004725D8(0.0f, 1.0f);
    v0 = func_004725D8(0.0f, 1.0f);
    src = (TexCoord *)(D_004B1210 + func_00472560(8) * 0x20);
    for (i = 0; i < 4; i++) {
        D_L00_00222258[i * 2] = src->u * scale + u0;
        D_L00_00222258[i * 2 + 1] = src->v * scale + v0;
        src++;
    }
    for (j = 0; j < 4; j++)
        D_L00_00222250[j] = D_0022C650[j];

    func_0044DAB0(&D_L00_00222250, 1);
}
