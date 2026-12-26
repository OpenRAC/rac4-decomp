#include "common.h"
#include "names/game.h"

extern void moby_set_rgb(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void moby_get_rgb(void *arg0, s32 *r, s32 *g, s32 *b);
extern void *moby_get_tint_vars(void *);

typedef struct {
    s16 frames;
    s16 mode;
    s32 color;
    union {
        s32 w;
        u8 b[4];
    } saved_color;
} TintState;

/* Sets a moby's color tint mode: saves the original color when no tint is active, records the
   target color (a default per mode when 0) and restarts the timer. Mode 0 restores the saved
   color. A repeat of the same mode and color, or of the same mode within 20 frames, is ignored. */
void moby_set_tint(void *moby, s32 mode, s32 color, TintState *tint) {
    s32 r;
    s32 g;
    s32 b;

    if (tint == 0) {
        tint = (TintState *)moby_get_tint_vars(moby);
        if (tint == 0) {
            return;
        }
    }
    if (mode == tint->mode && (color == tint->color || tint->frames < 0x14)) {
        return;
    }
    if (color == 0) {
        if (mode == 1) {
            color = (s32)0x800000F0;
        } else if (mode == 2) {
            color = (s32)0x80F00000;
        } else if (mode == 3) {
            color = (s32)0x8010A0A0;
        } else if (mode == 4) {
            color = (s32)0x80F0F0F0;
        } else if (mode == 5) {
            color = (s32)0x80804000;
        } else if (mode == 6) {
            color = (s32)0x80808080;
        } else if (mode == 0) {
            color = tint->saved_color.w;
        }
    }
    if (mode == 0 && tint->mode != 0) {
        b = tint->saved_color.b[2];
        g = tint->saved_color.b[1];
        r = tint->saved_color.b[0];
        moby_set_rgb(moby, r, g, b);
    } else if (tint->mode == 0) {
        moby_get_rgb(moby, &r, &g, &b);
        tint->saved_color.w = ((*(u8 *)((u8 *)moby + 0x23)) << 24) | (b << 16) | (g << 8) | r;
    }
    tint->color = color;
    tint->mode = mode;
    tint->frames = 0;
}
