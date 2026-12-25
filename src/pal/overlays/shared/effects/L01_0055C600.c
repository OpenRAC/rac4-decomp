/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    f32 f14;
    s32 f18;
    f32 f1C;
    u8 pad20[2];
    u8 f22;
    u8 f23;
    u8 pad24[2];
    u8 f26;
    u8 pad27[0x38 - 0x27];
    f32 f38;
    s32 f3C;
    f32 f40;
    u8 pad44[0x50 - 0x44];
    f32 f50;
} Type1;

typedef struct {
    Type1 *f0;
    u8 pad4[4];
    u8 *f8;
    u8 padC[0x14 - 0xC];
    s32 f14;
    u8 pad18[0x20 - 0x18];
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
} Type2;

extern s32 func_00454480(s32 color, s32 target, f32 blend);
extern f32 lerp_float(f32 a, f32 b, f32 t);

/* Blends the colour between the definition's key colours, adds the per-index byte weight, then eases the value from start to end. */
void func_L01_0055C600(Type2 *obj, f32 t, s32 index, s32 *color, f32 *out) {
    Type1 *def = obj->f0;
    s32 from;
    s32 to;
    f32 split;
    f32 frac;
    f32 start;
    f32 end;
    f32 mix;
    f32 extra;
    f32 ease;
    f32 r;
    s32 mode;

    if (def->f3C != 0) {
        split = obj->f24;
        if (t < split) {
            frac = t * obj->f28;
            from = def->f10;
            to = def->f3C;
            start = def->f14;
            end = def->f40;
            mode = def->f22;
        } else {
            frac = (t - split) * obj->f2C;
            from = def->f3C;
            to = def->f18;
            start = def->f40;
            end = def->f1C;
            mode = def->f23;
        }
    } else {
        split = 0.0f;
        frac = t * obj->f2C;
        from = def->f10;
        to = def->f18;
        start = def->f14;
        end = def->f1C;
        mode = def->f23;
    }
    frac = frac < 1.0f ? frac : 1.0f;
    frac = frac > 0.0f ? frac : 0.0f;
    if (def->f26 != 0 && (def->f3C == 0 || split <= t)) {
        mix = (obj->f20 - t) / (obj->f20 - split);
        *color = func_00454480(from, to, mix);
    } else {
        *color = func_00454480(from, to, frac);
    }
    if (obj->f8 != 0) {
        if (index < 0) {
            extra = obj->f8[obj->f14] * def->f50;
            *color = func_00454480(*color, def->f18, extra);
        } else {
            extra = obj->f8[index] * def->f50;
            *color = func_00454480(*color, def->f18, extra);
        }
    } else {
        extra = 0.0f;
    }
    switch (mode) {
    case 1:
        ease = 1.0f - frac;
        ease = 1.0f - ease * ease;
        break;
    case 2:
        ease = frac * frac;
        break;
    case 3:
        ease = 1.0f - frac;
        ease = 1.0f - ease * ease * ease;
        break;
    case 4:
        ease = frac * frac * frac;
        break;
    default:
        ease = frac;
        break;
    }
    r = lerp_float(start, end, ease);
    *out = r;
    if (obj->f8 != 0) {
        *out = r + extra * def->f38;
    }
}
