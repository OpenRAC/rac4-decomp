/* cflags: @divpad */
#include "common.h"
#include "names/game.h"

typedef struct Type2 {
    u8 pad0[4];
    s32 f4;
    u8 pad8[4];
    u8 fC;
    u8 padD[3];
    f32 f10;
    u8 pad14[4];
} Type2;

typedef struct Type1 Type1;
struct Type1 {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[4];
    Type2 *f34;
    void (*f38)(Type1 *, Type2 *, s32);
    u8 pad3C[4];
    f32 f40;
    u8 pad44[0xC];
    s32 f50;
    u8 pad54[4];
    s32 f58;
    f32 f5C;
    f32 f60;
    s32 f64;
    s32 f68;
};

s32 func_004A0E20(Type1 *p);
s32 gui_element_get_size(s32 handle, float *a, float *b);
s32 func_00504840(u32 a0, f32 a1, f32 a2, f32 a3, f32 a4);
void ui_list_layout_rows(Type1 *p);
void func_004A1698(Type1 *p);
f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
void func_004A0D78(Type1 *p, f32 *a, f32 *b, f32 *c, f32 *d, s32 mode);
s32 gui_element_set_position(s32 handle, f32 a, f32 b);
void func_004A0F98(Type1 *arg0, s32 arg1, f32 *arg2, f32 *arg3);

/* Updates a scrolling list for a frame: lays out and eases the scroll, places the scroll bar and
   visible rows, and redraws dirty ones. Returns nonzero when anything changed. */
s32 ui_list_update(Type1 *p)
{
    f32 x;
    f32 y;
    f32 a;
    f32 b;
    f32 c;
    f32 size;
    f32 lo;
    f32 hi;
    f32 left;
    f32 pos;
    f32 top;
    s32 changed;
    s32 i;
    s32 j;

    if (func_004A0E20(p) != 0) {
        gui_element_get_size(p->f2C, &x, &y);
        func_00504840(p->f2C + 2, 0.0f, 0.0f, x, y);
    }
    if (p->f58 & 1) {
        ui_list_layout_rows(p);
    }
    if (p->f58 & 2) {
        func_004A1698(p);
    }
    changed = p->f58 != 0;
    p->f58 = 0;
    if (math_approach_fraction(&p->f60, p->f5C, 0.2f, 0.001f) != 0.0f || changed) {
        func_004A0D78(p, &a, &a, &b, &c, 0);
        p->f68 = -1;
        p->f64 = p->f50;
        hi = c;
        if (p->f40 <= hi) {
            lo = 0.0f;
        } else {
            lo = (-p->f60 / p->f40) * hi;
            hi = hi - ((p->f40 - hi + p->f60) / p->f40) * hi;
        }
        left = b + 0.00390625f;
        func_00504840(p->f2C + 1, left, lo, left + 0.01953125f, hi);
        b *= 0.5f;
        for (j = 0; j < p->f50; j++) {
            pos = p->f60;
            pos -= p->f34[j].f10;
            gui_element_set_position(p->f34[j].f4, b, pos);
            func_004A0F98(p, j, &a, &size);
            size *= 0.5f;
            top = pos - size;
            pos = pos + size;
            if ((0.0f <= pos && pos < c) || (0.0f < top && top <= c)) {
                p->f64 = j < p->f64 ? j : p->f64;
                p->f68 = p->f68 < j ? j : p->f68;
            }
            p->f34[j].fC = 1;
        }
        changed = 1;
    }
    if (p->f38 != NULL) {
        for (i = p->f64; i <= p->f68; i++) {
            if (p->f34[i].fC) {
                changed = 1;
                p->f38(p, &p->f34[i], i);
                p->f34[i].fC = 0;
            }
        }
    }
    return changed;
}
