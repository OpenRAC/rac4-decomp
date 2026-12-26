/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x70];
    s32 frames_left;
    s16 tick_seconds;
    s16 tick_seconds_end;
    s32 delay;
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
} Player;

typedef struct {
    u8 pad00[0x20];
    f32 shake_strength;
    u8 pad24[4];
    s32 shake_frames;
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} Shake;

extern Shake view_cameras;
extern s32 game_frame_count;
extern s32 current_level[2];
extern s32 draw_callbacks[2];
extern Player *hero_list[];

extern s32 mission_moby_take_out_if_marked(void *);
extern s32 challenge_check_result(void *);
extern void meteor_shower_init(void *);
extern void func_L15_004A2598(void *);
extern void meteor_shower_burst(vu0_q);
extern void meteor_shower_intro(void);
extern void hud_popup_show_time_default(s32, s32, s32);
extern s32 timer_tick_pal(s32 *);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern s32 camera_test_sphere(f32, vu0_q, f32 *);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void func_00474368(void *, s32, s32);
extern s32 text_get(s32);

static __inline__ vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* A vector with its x, y and z set to a direction on the ground plane. */
static __inline__ vu0_q flat_direction(vu0_q v, f32 length, f32 angle) {
    f32 heading[2];
    vu0_q lanes, flat;
    s32 vf15;
    f32 x, y;

    lanes = vu0_call_c60(angle, vf15);
    heading[0] = vec_x(lanes);
    heading[1] = vec_x(__builtin_prot3w(lanes));
    x = heading[0];
    y = heading[1];
    x *= length;
    y *= length;
    flat = vu0_join(vu0_quad_floats(y, x), vu0_pair_const_q(0, 0));
    return vu0_set_xyz(v, flat);
}

static __inline__ vu0_q lift(f32 height) {
    return vu0_from_quad(pack(vu0_xy_const(0, 0), vu0_z_float_q(height)));
}

/* Runs the countdown of a mission object: when it ends, meteors start to fall around every player; until then it ticks each
 * second of the last part and each minute before that. target is read before it is set, as on the disc: only its w is left.
 * (The do { } while (0) keeps the choice of a random spot apart from the test that follows it.) */
void meteor_shower_update(Moby *moby) {
    if (mission_moby_take_out_if_marked(moby) == 0) {
        Vars *vars;

        if (moby->state == 0) {
            meteor_shower_init(moby);
        }
        vars = moby->vars;
        if (moby->state == 1) {
            if (timer_tick_pal(&vars->frames_left)) {
                sound_play_moby_pal(1, 0x130, moby);
                if (current_level[0] == 15) {
                    if (vars->delay == 0) {
                        meteor_shower_intro();
                        view_cameras.shake_strength = 0.1f;
                        view_cameras.shake_frames = 33;
                        view_cameras.f40 = 0.1f;
                        view_cameras.f48 = 33;
                        view_cameras.f2C = 0;
                        vars->delay = 100;
                    } else {
                        if (game_frame_count % 40 == 0) {
                            Player *player;
                            s32 i;

                            for (i = 0, player = hero_list[0]; i < 10; i++, player = hero_list[i]) {
                                if (player != 0) {
                                    vu0_q target;

                                    do {
                                        f32 length, angle, height;
                                        vu0_q above;

                                    again:
                                        length = rand_range_pal(15.0f, 40.0f);
                                        angle = rand_int_pal(0, 360) * 0.017453292f;
                                        target = flat_direction(target, length, angle);
                                        height = rand_range_pal(0.0f, 5.0f);
                                        above = player->position;
                                        above = vu0_add_xyz(above, lift(height));
                                        target = vu0_add_xyz(target, above);
                                    } while (0);
                                    if (camera_test_sphere(100.0f, target, 0) == -1) {
                                        goto again;
                                    }
                                    meteor_shower_burst(target);
                                    view_cameras.shake_strength = 0.1f;
                                    view_cameras.shake_frames = 33;
                                    view_cameras.f2C = 0;
                                }
                            }
                        }
                        callback_list_append_pal(draw_callbacks, func_L15_004A2598, 0);
                    }
                }
                timer_tick_pal(&vars->delay);
            } else if ((vars->tick_seconds_end * 50 >= vars->frames_left && vars->frames_left % 50 == 0) || vars->frames_left % 3000 == 0) {
                sound_play_moby_pal(0, 0x130, moby);
            }
            if (challenge_check_result(moby)) {
                func_00474368(moby, 2, -1);
            }
        }
        hud_popup_show_time_default(0, text_get(0x255D), vars->frames_left);
    }
}
