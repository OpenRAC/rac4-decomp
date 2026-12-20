#include "common.h"

/* PAL donor: src/pal/overlays/shared/L00_0068F4E8.c (4e2a09e9). */

typedef struct Obj {
    u8 pad0[0x8D];
    u8 x8D;
} Obj;

typedef union Col {
    s32 w;
    u8 c[4];
} Col;

typedef struct Rect {
    f32 v[8];
} Rect;

typedef struct Pair {
    u32 lo, hi;
} Pair;

typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

extern Obj D_004CD450;
/* Initial value from level 00; each level sharing this code holds its own pointer here. */
Obj *D_002202F8 __attribute__((weak)) = &D_004CD450;
extern s32 D_00223108[2];
extern f32 D_00223114;
extern Vec2 D_00223098[1];
extern f32 D_002230B8;

extern s32 func_00453C68(s32, s32, f32);
extern void func_L00_0068B628(s32, Pair *, Pair *, Col *);
extern f32 func_L00_0068B9B0(s32);
/* Packed EABI view of the two Vec2 arguments. The callee stores a0 and a1
 * as doublewords and reads the four coordinates at offsets 0, 4, 16, 20. */
extern void func_L00_00688B08(u64 a, u64 b, f32 *out, f32 sx, f32 sy, f32 inset, f32 angle, s32 scaled);

static inline void draw_part(Pair *a, Pair b, Rect *rect, s32 arg3, s32 idx, f32 scale) {
    func_L00_00688B08((u64)a->hi << 32 | a->lo, (u64)b.hi << 32 | b.lo, rect->v, D_00223098[idx].x,
                      D_00223098[idx].y, scale, D_002230B8, arg3);
}

/* Draws one menu bar: blends its colour for idx 1, then draws both parts. */
s32 func_L00_0068BD20(s32 idx, Col *col, Rect *rect, s32 arg3) {
    Pair first[2];
    Pair second[2];
    Pair a;
    f32 scale;
    s32 color = D_00223108[idx];

    if (idx == 1) {
        f32 blend = D_00223114;

        if (blend == 0.0f) {
            return 0;
        }
        if (D_002202F8->x8D != 0) {
            color = func_00453C68(color & 0xFF000000, color, blend);
        } else {
            color = func_00453C68(color & 0x00FFFFFF, color, blend);
        }
    }
    col[0].w = color;
    col[1].w = color;
    func_L00_0068B628(idx, first, second, col);
    scale = func_L00_0068B9B0(idx);
    a = first[0];
    draw_part(&a, second[0], rect, arg3, idx, scale);
    a = first[1];
    draw_part(&a, second[1], rect + 1, arg3, idx, scale);
    return 1;
}
