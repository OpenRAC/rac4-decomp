/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    s32 start_color;
    f32 start_size;
    s32 end_color;
    f32 end_size;
    u8 pad20[2];
    u8 first_ease_mode;
    u8 second_ease_mode;
    u8 pad24[2];
    u8 f26;
    u8 pad27[0x38 - 0x27];
    f32 size_weight_scale;
    s32 middle_color;
    f32 middle_size;
    u8 pad44[0x50 - 0x44];
    f32 color_weight_scale;
} Type1;

typedef struct {
    Type1 *style;
    u8 pad4[4];
    u8 *point_weights;
    u8 padC[0x14 - 0xC];
    s32 f14;
    u8 pad18[0x20 - 0x18];
    f32 f20;
    f32 split;
    f32 first_scale;
    f32 second_scale;
} Type2;

extern s32 color_mix_pal(s32 color, s32 target, f32 blend);
extern f32 lerp_float(f32 a, f32 b, f32 t);

/* Blends the colour between the definition's key colours, adds the per-index byte weight, then eases the value from start to end. */
void trail_get_point_style(Type2 *obj, f32 t, s32 index, s32 *color, f32 *out) {
    Type1 *def = obj->style;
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

    if (def->middle_color != 0) {
        split = obj->split;
        if (t < split) {
            frac = t * obj->first_scale;
            from = def->start_color;
            to = def->middle_color;
            start = def->start_size;
            end = def->middle_size;
            mode = def->first_ease_mode;
        } else {
            frac = (t - split) * obj->second_scale;
            from = def->middle_color;
            to = def->end_color;
            start = def->middle_size;
            end = def->end_size;
            mode = def->second_ease_mode;
        }
    } else {
        split = 0.0f;
        frac = t * obj->second_scale;
        from = def->start_color;
        to = def->end_color;
        start = def->start_size;
        end = def->end_size;
        mode = def->second_ease_mode;
    }
    frac = frac < 1.0f ? frac : 1.0f;
    frac = frac > 0.0f ? frac : 0.0f;
    if (def->f26 != 0 && (def->middle_color == 0 || split <= t)) {
        mix = (obj->f20 - t) / (obj->f20 - split);
        *color = color_mix_pal(from, to, mix);
    } else {
        *color = color_mix_pal(from, to, frac);
    }
    if (obj->point_weights != 0) {
        if (index < 0) {
            extra = obj->point_weights[obj->f14] * def->color_weight_scale;
            *color = color_mix_pal(*color, def->end_color, extra);
        } else {
            extra = obj->point_weights[index] * def->color_weight_scale;
            *color = color_mix_pal(*color, def->end_color, extra);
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
    if (obj->point_weights != 0) {
        *out = r + extra * def->size_weight_scale;
    }
}
