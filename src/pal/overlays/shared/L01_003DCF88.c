/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    s32 fC;
    u8 f10;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[3];
    u8 f23;
    Class *f24;
    u8 pad28[0x70 - 0x28];
    f32 f70;
    u8 pad74[0xAC - 0x74];
    Vars *fAC;
    u8 padB0[0xC0 - 0xB0];
    vu0_q fC0[3];
    vu0_q fF0;
} Moby;

extern void func_0046C6B0(void *);
extern s32 lerp_int(s32, s32, f32);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_00477680__pal(void *, void *);
extern vu0_q func_0047B5F8(vu0_q, s32);
extern void matrix_turn_half_away(void *, vu0_q, void *);

extern s32 game_frame_count;
extern s32 D_0021EEA8;

/* Grow a puff over about a second: its size and height follow its age, it fades in at the start and out at the end, and then it is deleted. */
void func_L01_003DCF88(Moby *moby)
{
    f32 basis[12];
    Vars *vars = moby->fAC;
    f32 time = game_frame_count - vars->fC;
    f32 length = (((s32)moby >> 8) % 20 * 5 + 2) / 6 + 50;
    f32 age = time / length;
    f32 fade;

    if (vars->f10) {
        f32 size = moby->f24->f24 * 20.0f;
        f32 drop = age * 9.0f;
        f32 z;

        moby->f70 = size * age;
        z = vars->f8 + (age * 7.0f - drop * age) - age * 4.0f;
        moby->f10 = vu0_set_z(moby->f10, vu0_float_x(z));
    } else if (age < 0.33333299f) {
        moby->f70 = moby->f24->f24 * func_00475FB0(vars->f0, vars->f4, age * 3.0f);
    } else {
        f32 rest = (age - 0.33333299f) * 1.5f;
        f32 z;

        moby->f70 = moby->f24->f24 * func_00475FB0(vars->f4, vars->f4 + vars->f4, rest);
        z = vars->f8 + func_00475FB0(0.0f, moby->f70 / moby->f24->f24 * -0.75f, rest);
        moby->f10 = vu0_set_z(moby->f10, vu0_float_x(z));
    }
    if (age < 0.1f) {
        fade = 10.0f;
        fade *= age;
        fade = fade < 0.0f ? 0.0f : fade;
        moby->f23 = lerp_int(0, 0x80, fade);
    } else if (age > 0.9f) {
        fade = 1.0f;
        fade -= age;
        fade *= 10.0f;
        fade = fade < 0.0f ? 0.0f : fade;
        moby->f23 = lerp_int(0, 0x80, fade);
    } else {
        moby->f23 = 0x80;
    }
    if (D_0021EEA8) {
        matrix_turn_half_away(moby->fC0, func_0047B5F8(moby->f10, 0), basis);
        func_00477680__pal(moby->fC0, &moby->fF0);
    }
    if (age >= 1.0f)
        func_0046C6B0(moby);
}
