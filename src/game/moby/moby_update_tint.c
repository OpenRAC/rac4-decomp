/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/game.h"

typedef struct {
    s16 frames;
    s16 mode;
    s32 color;
    s32 saved_color;
    s32 flags;
} TintState;

typedef struct {
    u8 pad00[0x23];
    u8 f23;
} Moby;

extern f32 math_cos(f32);
extern u32 color_mix(u32, u32, f32);
extern void moby_set_rgb(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void moby_get_rgb(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);
extern void *moby_get_tint_vars(void *);
extern void moby_clear_tint(void *arg0, void *arg1);

static inline f32 ratio(s32 t, f32 span) {
    return (f32)t / span;
}

static inline f32 wave(s32 t, s32 period) {
    return math_cos((f32)(t % period) * 6.2831855f / (f32)period - 3.1415927f) * 0.5f + 0.5f;
}

/* Advances a moby's color tint by one frame: mode 0 records the current color, 1 flashes and
   fades back, 2 and 3 pulse, 4 blinks, 5 holds the target color and 6 fades over 30 frames;
   finished tints are cleared. */
void moby_update_tint(Moby *moby, TintState *tint) {
    s32 r, g, b;
    s32 a;
    s32 color;
    f32 f;
    f32 len;

    if (tint == 0) {
        tint = moby_get_tint_vars(moby);
        if (tint == 0) {
            return;
        }
    }
    switch (tint->mode) {
    case 0:
        if (!(tint->flags & 2)) {
            moby_get_rgb(moby, &r, &g, &b);
            tint->saved_color = (moby->f23 << 24) | (b << 16) | (g << 8) | r;
        }
        break;
    case 1:
        if (tint->frames < 5) {
            color = color_mix(tint->saved_color, tint->color, (f32)tint->frames * 0.25f);
            a = (u32)color >> 24;
            b = (color >> 16) & 0xFF;
            g = (color >> 8) & 0xFF;
            r = color & 0xFF;
            moby_set_rgb(moby, r, g, b);
            if (tint->flags & 1) {
                moby->f23 = a;
            }
        } else if (tint->frames < 0x14) {
            color = color_mix(tint->color, tint->saved_color, ratio(tint->frames - 5, 14.0f));
            a = (u32)color >> 24;
            b = (color >> 16) & 0xFF;
            g = (color >> 8) & 0xFF;
            r = color & 0xFF;
            moby_set_rgb(moby, r, g, b);
            if (tint->flags & 1) {
                moby->f23 = a;
            }
        } else {
            moby_clear_tint(moby, tint);
        }
        break;
    case 2:
        if (tint->frames < 0x28) {
            color = color_mix(tint->saved_color, tint->color, wave(tint->frames, 20));
            a = (u32)color >> 24;
            b = (color >> 16) & 0xFF;
            g = (color >> 8) & 0xFF;
            r = color & 0xFF;
            moby_set_rgb(moby, r, g, b);
            if (tint->flags & 1) {
                moby->f23 = a;
            }
        } else {
            moby_clear_tint(moby, tint);
        }
        break;
    case 3:
        color = color_mix(tint->saved_color, tint->color, wave(tint->frames, 60));
        a = (u32)color >> 24;
        b = (color >> 16) & 0xFF;
        g = (color >> 8) & 0xFF;
        r = color & 0xFF;
        moby_set_rgb(moby, r, g, b);
        if (tint->flags & 1) {
            moby->f23 = a;
        }
        break;
    case 4:
        if (tint->frames >= 0x28) {
            moby_clear_tint(moby, tint);
        } else {
            if (tint->frames % 6 < 3) {
                a = (u32)tint->saved_color >> 24;
                b = (tint->saved_color >> 16) & 0xFF;
                g = (tint->saved_color >> 8) & 0xFF;
                r = tint->saved_color & 0xFF;
            } else {
                a = (u32)tint->color >> 24;
                b = (tint->color >> 16) & 0xFF;
                g = (tint->color >> 8) & 0xFF;
                r = tint->color & 0xFF;
            }
            moby_set_rgb(moby, r, g, b);
            if (tint->flags & 1) {
                moby->f23 = a;
            }
        }
        break;
    case 5:
        a = (u32)tint->color >> 24;
        b = (tint->color >> 16) & 0xFF;
        g = (tint->color >> 8) & 0xFF;
        r = tint->color & 0xFF;
        moby_set_rgb(moby, r, g, b);
        if (tint->flags & 1) {
            moby->f23 = a;
        }
        break;
    case 6:
        len = 30.0f;
        f = (f32)tint->frames / len;
        f = (f < 1.0f) ? f : 1.0f;
        f = (f > 0.0f) ? f : 0.0f;
        color = color_mix(tint->color, tint->saved_color, f);
        a = (u32)color >> 24;
        b = (color >> 16) & 0xFF;
        g = (color >> 8) & 0xFF;
        r = color & 0xFF;
        moby_set_rgb(moby, r, g, b);
        if (tint->flags & 1) {
            moby->f23 = a;
        }
        if (f >= 1.0f) {
            moby_clear_tint(moby, tint);
        }
        break;
    }
    tint->frames++;
}
