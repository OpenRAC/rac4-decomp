/* Not matching yet: BYTES 137/1616 (70 words differ) (tools/try_func.py func_0050D408 --diff). Not part of the build. */
#include "common.h"

extern void func_0050C368(void *, void *);
extern void func_0050DA70(f32 *p, f32 lo, f32 hi);
extern void func_0044AB20(s32 x1, s32 y1, s32 x2, s32 y2, u32 upper, const s32 *colors);
extern f32 D_00220AE4;
extern f32 D_00220AE8;

typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    s32 f10;
    s32 f14;
} Type2;

typedef struct Type1 Type1;
typedef struct {
    char _p0[0x28];
    void (*f28)(Type1 *, s32, Type2 *, s32);
} Type3;

struct Type1 {
    char _p0[0x8];
    Type3 *f8;
    u32 fC;
    char _p10[0x14];
    f32 f24;
    f32 f28;
    char _p2C[0x4];
    u32 f30;
    u32 f34;
    char _p38[0x8];
    f32 f40;
    f32 f44;
};

static inline u64 func_0050D408_bit(u64 x, s32 n) {
    return (x >> n) & 1;
}

static inline void func_0050D408_fill(u32 color, f32 x0, f32 y0, f32 x1, f32 y1) {
    s32 colors[4] = { color, color, color, color };
    func_0044AB20((s32)(x0 * D_00220AE4), (s32)(y0 * D_00220AE8), (s32)(x1 * D_00220AE4), (s32)(y1 * D_00220AE8), 0xFFFFF0, colors);
}

/* Draws the four edges of a frame round the object's rect, each with an optional shadow pass, alpha scaled by arg2. */
void func_0050D408(Type1 *arg0, s32 arg1, f32 arg2) {
    Type2 r;
    u32 color;
    u32 shadow;

    r.x0 = 0.0f;
    r.y0 = 0.0f;
    r.x1 = 1.0f;
    r.y1 = 1.0f;
    r.f10 = 0;
    r.f14 = 0;
    arg0->f8->f28(arg0, arg1, &r, 1);
    func_0050C368(arg0, &r);
    color = arg0->f30;
    shadow = arg0->f34;
    if (arg2 < 0.999f) {
        shadow = (color & 0xFFFFFF) | ((s32)((f32)(color >> 24) * arg2) << 24);
        color = (color & 0xFFFFFF) | ((s32)((f32)(color >> 24) * arg2) << 24);
    }
    {
        f32 x0 = r.x0;
        f32 y0 = r.y0 + arg0->f44;
        f32 x1 = r.x0 + arg0->f40;
        f32 y1 = r.y1 - arg0->f44;
        func_0050DA70(&y0, r.y0, r.y1);
        func_0050DA70(&x1, r.x0, r.x1);
        func_0050DA70(&y1, r.y0, r.y1);
        if (func_0050D408_bit(arg0->fC, 6)) {
            f32 dx = arg0->f24;
            f32 dy = arg0->f28;
            func_0050D408_fill(shadow, x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        func_0050D408_fill(color, x0, y0, x1, y1);
    }
    {
        f32 x0 = r.x1 - arg0->f40;
        f32 y0 = r.y0 + arg0->f44;
        f32 x1 = r.x1;
        f32 y1 = r.y1 - arg0->f44;
        func_0050DA70(&y0, r.y0, r.y1);
        func_0050DA70(&x0, r.x0, r.x1);
        func_0050DA70(&y1, r.y0, r.y1);
        if (func_0050D408_bit(arg0->fC, 6)) {
            f32 dx = arg0->f24;
            f32 dy = arg0->f28;
            func_0050D408_fill(shadow, x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        func_0050D408_fill(color, x0, y0, x1, y1);
    }
    {
        f32 x0 = r.x0;
        f32 y0 = r.y0;
        f32 x1 = r.x1;
        f32 y1 = r.y0 + arg0->f44;
        func_0050DA70(&y1, r.y0, r.y1);
        if (func_0050D408_bit(arg0->fC, 6)) {
            f32 dx = arg0->f24;
            f32 dy = arg0->f28;
            func_0050D408_fill(shadow, x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        func_0050D408_fill(color, x0, y0, x1, y1);
    }
    {
        f32 x0 = r.x0;
        f32 y0 = r.y1 - arg0->f44;
        f32 x1 = r.x1;
        f32 y1 = r.y1;
        func_0050DA70(&y0, r.y0, r.y1);
        if (func_0050D408_bit(arg0->fC, 6)) {
            f32 dx = arg0->f24;
            f32 dy = arg0->f28;
            func_0050D408_fill(shadow, x0 + dx, y0 + dy, x1 + dx, y1 + dy);
        }
        func_0050D408_fill(color, x0, y0, x1, y1);
    }
}
