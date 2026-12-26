/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q start_position;
    f32 bob_phase;
    f32 f14;
    f32 facing_yaw;
    s32 linked_index;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[0x2E];
    s32 tint_color;
    u8 pad64[0x48];
    Vars *pvars;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF;
    vu0_q fC0;
    u8 padD0[0x30];
} Moby;

extern s32 game_frame_count;
extern s32 D_00222B50[2];
extern Moby *moby_array;
extern vu0_q camera_position;

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_delete(Moby *);
extern f32 rand_angle(void);
extern void moby_set_state(Moby *, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void moby_position_sine_bob(Moby *, f32, f32, f32, f32 *, f32 *);
extern s32 ui_player_set_mode_level(s32, s32, f32);
extern s32 color_pulse(s32, s32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Dot product of two directions. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vec_x(saved[0]);
}

/* Bobs an object and lets its colour pulse with the angle it is seen from; sets off its effect and removes it when it is hit. */
void bobbing_glow_prop_update(Moby *moby) {
    Vars *vars = moby->pvars;

    if (moby->state == 0) {
        vars->bob_phase = rand_angle();
        *(vu0_q *)vars = moby->position;
        moby_set_state(moby, 1, -1);
    }
    if (moby->fBE & 4) {
        if (vars->linked_index != -1) {
            moby_array[vars->linked_index].fBE |= 4;
        }
        sound_play_moby(0, 0, moby);
        explosion_spawn(moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0,
                      0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF,
                      0x3064FF, 0, 0, 0, *(vu0_q *)D_00222B50);
        moby_delete(moby);
        return;
    }
    if (moby->f31 != 0) {
        f32 angle = ((f32)(game_frame_count % 60) / 60.0f * 2.0f - 1.0f) * 3.1415927f;
        s32 first = color_pulse(0x80202080, 0x20202040, angle);
        s32 second = color_pulse(0x80400000, 0x20000000, angle);
        f32 facing = fabs_asm(dot(unit_of(vu0_sub_xyz(camera_position, moby->position)), moby->fC0));

        facing = facing * facing;
        vars->facing_yaw = facing;
        moby->tint_color = ui_player_set_mode_level(second, first, facing);
    }
    moby_position_sine_bob(moby, 0.1f, 0.08726647f, vu0_lane_z(vars->start_position), &vars->bob_phase, &vars->f14);
}
