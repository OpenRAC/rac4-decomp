/* cflags: @divpad -ffast-math */
#include "common.h"

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    s32 f8;
    s32 fC;
} Entry;

typedef struct {
    u8 pad00[0x23];
    u8 f23;
} Obj;

extern f32 func_00454140(f32);
extern u32 func_00454480(u32, u32, f32);
extern void func_00470990(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_004709A8(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);
extern void *func_00477870(void *);
extern void func_00477A40(void *arg0, void *arg1);

static inline f32 ratio(s32 t, f32 span) {
    return (f32)t / span;
}

static inline f32 wave(s32 t, s32 period) {
    return func_00454140((f32)(t % period) * 6.2831855f / (f32)period - 3.1415927f) * 0.5f + 0.5f;
}

/* Advances a colour effect entry: captures, fades, pulses or blinks the object's packed colour. */
void func_00477AD0(Obj *obj, Entry *e) {
    s32 r, g, b;
    s32 a;
    s32 color;
    f32 f;
    f32 len;

    if (e == 0) {
        e = func_00477870(obj);
        if (e == 0) {
            return;
        }
    }
    switch (e->f2) {
    case 0:
        if (!(e->fC & 2)) {
            func_004709A8(obj, &r, &g, &b);
            e->f8 = (obj->f23 << 24) | (b << 16) | (g << 8) | r;
        }
        break;
    case 1:
        if (e->f0 < 4) {
            color = func_00454480(e->f8, e->f4, (f32)e->f0 * 0.25f);
            a = (u32)color >> 24;
            b = (color >> 16) & 0xFF;
            g = (color >> 8) & 0xFF;
            r = color & 0xFF;
            func_00470990(obj, r, g, b);
            if (e->fC & 1) {
                obj->f23 = a;
            }
        } else if (e->f0 < 0x11) {
            color = func_00454480(e->f4, e->f8, ratio(e->f0 - 5, 14.0f));
            a = (u32)color >> 24;
            b = (color >> 16) & 0xFF;
            g = (color >> 8) & 0xFF;
            r = color & 0xFF;
            func_00470990(obj, r, g, b);
            if (e->fC & 1) {
                obj->f23 = a;
            }
        } else {
            func_00477A40(obj, e);
        }
        break;
    case 2:
        if (e->f0 < 0x28) {
            color = func_00454480(e->f8, e->f4, wave(e->f0, 20));
            a = (u32)color >> 24;
            b = (color >> 16) & 0xFF;
            g = (color >> 8) & 0xFF;
            r = color & 0xFF;
            func_00470990(obj, r, g, b);
            if (e->fC & 1) {
                obj->f23 = a;
            }
        } else {
            func_00477A40(obj, e);
        }
        break;
    case 3:
        color = func_00454480(e->f8, e->f4, wave(e->f0, 60));
        a = (u32)color >> 24;
        b = (color >> 16) & 0xFF;
        g = (color >> 8) & 0xFF;
        r = color & 0xFF;
        func_00470990(obj, r, g, b);
        if (e->fC & 1) {
            obj->f23 = a;
        }
        break;
    case 4:
        if (e->f0 >= 0x28) {
            func_00477A40(obj, e);
        } else {
            if (e->f0 % 6 < 3) {
                a = (u32)e->f8 >> 24;
                b = (e->f8 >> 16) & 0xFF;
                g = (e->f8 >> 8) & 0xFF;
                r = e->f8 & 0xFF;
            } else {
                a = (u32)e->f4 >> 24;
                b = (e->f4 >> 16) & 0xFF;
                g = (e->f4 >> 8) & 0xFF;
                r = e->f4 & 0xFF;
            }
            func_00470990(obj, r, g, b);
            if (e->fC & 1) {
                obj->f23 = a;
            }
        }
        break;
    case 5:
        a = (u32)e->f4 >> 24;
        b = (e->f4 >> 16) & 0xFF;
        g = (e->f4 >> 8) & 0xFF;
        r = e->f4 & 0xFF;
        func_00470990(obj, r, g, b);
        if (e->fC & 1) {
            obj->f23 = a;
        }
        break;
    case 6:
        len = 25.333334f;
        f = (f32)e->f0 / len;
        f = (f < 1.0f) ? f : 1.0f;
        f = (f > 0.0f) ? f : 0.0f;
        color = func_00454480(e->f4, e->f8, f);
        a = (u32)color >> 24;
        b = (color >> 16) & 0xFF;
        g = (color >> 8) & 0xFF;
        r = color & 0xFF;
        func_00470990(obj, r, g, b);
        if (e->fC & 1) {
            obj->f23 = a;
        }
        if (f >= 1.0f) {
            func_00477A40(obj, e);
        }
        break;
    }
    e->f0++;
}
