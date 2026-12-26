#include "common.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x22];
    u8 x22;
} Vars;

typedef struct {
    u8 pad0[0x10];
    u128 x10;
    u8 pad20[0xAC - 0x20];
    Vars *xAC;
    u8 padB0[0xC0 - 0xB0];
    u128 xC0[3];
} Mob;

extern u8 D_003AB250[];
extern void explosive_shot_draw_blast_strip_duplicate(Mob *, void *, s32, u128 *, s32, s32, s32, s32, s32,
                              f32, f32, f32, f32, f32, f32, f32);

/* Draws the blast: builds a matrix from the moby's basis and position and draws with a ramp that
   reaches full over 33 frames of the countdown byte. */
void ground_blast_draw(Mob *moby) {
    u128 buf[4];
    Vars *v = moby->xAC;
    s32 ramp_frames = 33;
    f32 fade;

    u128 *p = moby->xC0;
    u128 *b = buf;

    b[0] = p[2];
    b[1] = moby->xC0[0];
    b[2] = p[1];
    b[3] = moby->x10;
    if (v->x22 <= ramp_frames) {
        fade = (f32)v->x22 / (f32)ramp_frames;
    } else {
        fade = 1.0f;
    }
    explosive_shot_draw_blast_strip_duplicate(moby, D_003AB250, 3, buf, 0x45, 2, 0x597B98, 0x162A3C, 0x10,
                      0.7f, 2.5f, (f32)v->x22 / 33.0f, fade, 5.0f, 1.25f, 1.75f);
}
