/* cflags: -G0 */
#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Type1 {
    u8 pad0[0x22];
    u8 frames_left;
} Type1;

typedef struct M_004C9148 {
    u8 pad0[0x10];
    u128 pos;
    u8 pad20[0xAC - 0x20];
    Type1 *pvars;
    u8 padB0[0xC0 - 0xB0];
    u128 mtx[3];
} M_004C9148;

extern u8 D_003AB250[];
extern void func_004C8F08(M_004C9148 *, void *, s32, u128 *, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32);

/* Draws the blast: builds a matrix from the moby's basis and position and draws with a ramp that
   reaches full over 40 frames of the countdown byte. */
void ground_blast_draw(M_004C9148 *moby) {
    u128 m[4];
    u128 *src;
    u128 *p = m;
    Type1 *vars;
    s32 ramp_frames;
    f32 fade;

    src = moby->mtx;
    vars = moby->pvars;
    ramp_frames = 40;
    p[0] = src[2];
    p[1] = moby->mtx[0];
    p[2] = src[1];
    p[3] = moby->pos;
    if (vars->frames_left <= ramp_frames) {
        fade = (f32)vars->frames_left / (f32)ramp_frames;
    } else {
        fade = 1.0f;
    }
    func_004C8F08(moby, D_003AB250, 3, m, 0x45, 2, 0x597B98, 0x162A3C, 0x10,
                  0.7f, 2.5f, (f32)vars->frames_left / 40.0f, fade, 5.0f, 1.25f, 1.75f);
}
