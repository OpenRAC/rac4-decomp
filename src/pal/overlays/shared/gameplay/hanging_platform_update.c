/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0xE4];
    f32 fE4;
    u8 padE8[0xF0 - 0xE8];
    s16 mode;
    s16 moving;
    f32 low;
    f32 high;
    u8 padFC[0x106 - 0xFC];
    u8 arrived;
    f32 speed;
    s32 f10C;
    f32 bob_phase;
    f32 f114;
    f32 wobble_angle;
    f32 f11C;
    u8 pad120[0x138 - 0x120];
    s16 f138;
    s16 shake_frames;
    s16 wait_frames;
    s16 timer;
    u8 pad140[0x160 - 0x140];
    vu0_q home;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x60 - 0x21];
    u32 tint_color;
    u8 pad64[0xAC - 0x64];
    Vars *pvars;
    u8 padB0[0xBE - 0xB0];
    u8 entered;
    u8 padBF[0xF0 - 0xBF];
    f32 pitch;
} Moby;

typedef struct {
    u8 pad0[0x25CC];
    s32 state;
} Hero;

extern s32 game_state;
extern s32 current_level;
extern s32 D_0021F218;
extern Hero *hero_pointers_pal[];

extern s32 timer_tick_short(s16 *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern void func_00474368(void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_approach_accel_pal(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void moby_wobble_pal(Moby *, f32 *, f32 *, f32, f32, f32);
extern void sound_stop_by_index(s32, void *);
extern s32 sound_play_moby_pal(s32, u32, void *);
extern s32 func_L00_005A1078(void);
extern void moby_position_sine_bob(Moby *, f32 *, f32 *, f32, f32, f32);
extern s32 platform_init(Moby *);
extern void platform_hurt_and_burst(Moby *);
extern s32 platform_part_follow_parent(Moby *);
extern s32 platform_go_to_first_height(Moby *);
extern s32 platform_go_to_second_height(Moby *);
extern s32 platform_go_below_second_height(Moby *);
extern s32 platform_flip_over(Moby *);
extern s32 platform_flip_upright(Moby *);
extern s32 platform_start_timed_mode(Moby *);
extern s32 platform_end_timed_mode(Moby *);
extern s32 platform_check_hero_standing(Moby *);
extern s32 sound_voice_is_active(s32, void *);

/* Whether this is the first run of the current state. */
static inline s32 enterState(Moby *moby) {
    s32 first = (moby->entered ^ 1) & 1;

    if (first != 0) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* The sound of the moving object, unless it plays already. */
static inline void hum(Moby *moby) {
    if (sound_voice_is_active(0, moby) == 0) {
        if (game_state == 1 || func_L00_005A1078() != 0) {
            sound_play_moby_pal(0, 0x114, moby);
        } else {
            sound_play_moby_pal(0, 4, moby);
        }
    }
}

static inline void play(s32 sound, Moby *moby) {
    if (game_state == 1 || func_L00_005A1078() != 0) {
        sound_play_moby_pal(sound, 0x110, moby);
    } else {
        sound_play_moby_pal(sound, 0, moby);
    }
}

static inline void setZ(vu0_q *v, vu0_q z) {
    *v = vu0_set_z(*v, z);
}

static inline void addX(vu0_q *v, vu0_q x) {
    *v = vu0_add_x(*v, x);
}

static inline void addY(vu0_q *v, vu0_q y) {
    *v = vu0_add_y(*v, y);
}

static inline void addZ(vu0_q *v, vu0_q z) {
    *v = vu0_add_z(*v, z);
}

static inline void setFlag(s16 *flag) {
    *flag = 1;
}

static inline f32 at(const f32 *height) {
    return *height;
}

/* A thing that moves between two heights, tips over and shakes. */
void hanging_platform_update(Moby *moby) {
    Vars *vars = moby->pvars;

    if (platform_part_follow_parent(moby) != 0) {
        return;
    }
    if (platform_init(moby) != 0) {
        return;
    }
    if ((current_level == 0xF || current_level == 0x23) && D_0021F218 == 3 && game_state == 2) {
        return;
    }
    switch (vars->mode) {
    case 0:
        vars->fE4 = 0.0f;
        moby->tint_color = vars->f138 == -1 ? 0xFF20FF20 : 0xFF106060;
        if (platform_flip_upright(moby) != 0) {
            moby->tint_color = 0xFF106060;
            break;
        }
        if (platform_go_to_first_height(moby) != 0) {
            break;
        }
        vars->moving = 0;
        if (platform_start_timed_mode(moby) != 0) {
            break;
        }
        if (vars->f10C != 0) {
            break;
        }
        moby_position_sine_bob(moby, &vars->bob_phase, &vars->f114, 0.05f, 0.05235988f, vars->low);
        moby_wobble_pal(moby, &vars->wobble_angle, &vars->f11C, 0.017453292f, 0.06981318f, 0.10471976f);
        break;
    case 1:
        vars->fE4 = 10.0f;
        moby->tint_color = 0xFF0000FF;
        if (platform_flip_over(moby) != 0) {
            break;
        }
        if (platform_go_to_second_height(moby) != 0) {
            break;
        }
        vars->moving = 0;
        if (vars->f10C != 0) {
            break;
        }
        moby_position_sine_bob(moby, &vars->bob_phase, &vars->f114, 0.05f, 0.05235988f, vars->high);
        break;
    case 2: {
        f32 a, b, c;

        vars->fE4 = 0.0f;
        moby->tint_color = 0xFF20FF20;
        if (platform_flip_upright(moby) != 0) {
            break;
        }
        if (platform_go_to_second_height(moby) != 0) {
            break;
        }
        vars->moving = 0;
        a = rand_range_pal(0.025f, 0.05f);
        moby_position_sine_bob(moby, &vars->bob_phase, &vars->f114, a, rand_range_pal(75.0f, 150.0f) * 0.017453292f * 0.020000001f,
                          vars->high);
        moby_wobble_pal(moby, &vars->wobble_angle, &vars->f11C, 0.017453292f,
                      rand_range_pal(100.0f, 200.0f) * 0.017453292f * 0.020000001f, 0.10471976f);
        break;
    }
    case 3:
        vars->fE4 = 0.0f;
        moby->tint_color = 0xFF20FF20;
        if (platform_flip_upright(moby) != 0) {
            break;
        }
        if (platform_go_below_second_height(moby) != 0) {
            break;
        }
        vars->moving = 0;
        platform_end_timed_mode(moby);
        break;
    case 4:
        vars->fE4 = 10.0f;
        moby->tint_color = 0xFF0000FF;
        if (platform_go_to_first_height(moby) != 0) {
            break;
        }
        if (platform_flip_over(moby) != 0) {
            break;
        }
        vars->moving = 0;
        if (platform_end_timed_mode(moby) != 0) {
            break;
        }
        if (vars->f10C != 0) {
            break;
        }
        moby_position_sine_bob(moby, &vars->bob_phase, &vars->f114, 0.05f, 0.05235988f, vars->low);
        break;
    case 5:
        vars->fE4 = 0.0f;
        moby->tint_color = 0x80C00000;
        if (platform_flip_upright(moby) != 0) {
            break;
        }
        if (platform_go_to_first_height(moby) != 0) {
            break;
        }
        if (platform_check_hero_standing(moby) != 0) {
            break;
        }
        vars->moving = 0;
        if (platform_start_timed_mode(moby) != 0) {
            break;
        }
        if (vars->f10C != 0) {
            break;
        }
        moby_position_sine_bob(moby, &vars->bob_phase, &vars->f114, 0.05f, 0.05235988f, vars->low);
        moby_wobble_pal(moby, &vars->wobble_angle, &vars->f11C, 0.017453292f, 0.06981318f, 0.10471976f);
        break;
    }
    if (vars->mode != 2 && vars->mode != 3) {
        platform_hurt_and_burst(moby);
    }
    switch (moby->state) {
    case 2: {
        f32 z, rest;

        if (enterState(moby)) {
            sound_stop_by_index(1, moby);
        }
        hum(moby);
        z = vu0_lane_z(moby->position);
        rest = math_approach_accel(&z, &vars->speed, at(&vars->low), 0.004f, 0.004f, 0.060000002f);
        setZ(&moby->position, vu0_load_x(z));
        if (fabs_asm(rest) <= 0.001f) {
            vars->arrived = 1;
            sound_stop_by_index(0, moby);
            func_00474368(moby, 1, -1);
        }
        break;
    }
    case 3: {
        f32 z, rest;

        if (enterState(moby)) {
            sound_stop_by_index(1, moby);
        }
        hum(moby);
        z = vu0_lane_z(moby->position);
        rest = math_approach_accel(&z, &vars->speed, at(&vars->high), 0.004f, 0.004f, 0.060000002f);
        setZ(&moby->position, vu0_float_x(z));
        if (fabs_asm(rest) <= 0.001f) {
            vars->arrived = 1;
            sound_stop_by_index(0, moby);
            func_00474368(moby, 1, -1);
        }
        break;
    }
    case 4: {
        f32 z, rest;

        if (enterState(moby)) {
            sound_stop_by_index(1, moby);
        }
        hum(moby);
        z = vu0_lane_z(moby->position);
        rest = math_approach_accel(&z, &vars->speed, at(&vars->high) - 3.0f, 0.004f, 0.004f, 0.060000002f);
        setZ(&moby->position, vu0_float_x(z));
        if (fabs_asm(rest) <= 0.001f) {
            vars->arrived = 1;
            sound_stop_by_index(0, moby);
            func_00474368(moby, 1, -1);
        }
        break;
    }
    case 5:
        if (enterState(moby)) {
            vars->timer = (vars->shake_frames * 5 + 2) / 6;
            moby->position = vars->home;
            setFlag(&vars->moving);
            play(2, moby);
        }
        moby->position = vars->home;
        addX(&moby->position, vu0_float_x(rand_range_signed_pal(-0.05f, 0.05f)));
        addY(&moby->position, vu0_float_x(rand_range_signed_pal(-0.05f, 0.05f)));
        addZ(&moby->position, vu0_float_x(rand_range_signed_pal(-0.05f, 0.05f)));
        if (timer_tick_short(&vars->timer) != 0) {
            moby->position = vars->home;
            func_00474368(moby, 6, -1);
        }
        break;
    case 6: {
        f32 z;

        if (enterState(moby)) {
            sound_stop_by_index(1, moby);
            vars->moving = 1;
        }
        if (vars->high == 0.0f) {
            vars->high = collision_ground_height(moby->position, 0, moby, 0.5f, 64.0f);
        }
        z = vu0_lane_z(moby->position);
        math_approach_accel(&z, &vars->speed, at(&vars->high) - 3.0f, 0.016f, 0.016f, 0.40000004f);
        setZ(&moby->position, vu0_float_x(z));
        if (fabs_asm(vec_z(moby->position) - (vars->high - 3.0f)) < 0.1f) {
            func_00474368(moby, 7, -1);
        }
        break;
    }
    case 7: {
        s32 i;
        Hero *hero;

        if (enterState(moby)) {
            sound_stop_by_index(1, moby);
            vars->timer = ((vars->wait_frames + rand_int_pal(0, 0x1E)) * 5 + 2) / 6;
            vars->moving = 1;
        }
        if (timer_tick_short(&vars->timer) != 0) {
            func_00474368(moby, 2, -1);
        }
        for (i = 0, hero = hero_pointers_pal[0]; i < 10; hero = hero_pointers_pal[++i]) {
            if (hero != NULL && hero->state == 0x92) {
                play(3, moby);
                moby->position = vars->home;
                func_00474368(moby, 1, -1);
                break;
            }
        }
        break;
    }
    case 8: {
        f32 rest;

        hum(moby);
        rest = fabs_asm(angle_approach_accel_pal(&moby->pitch, 3.1415927f, &vars->speed, 1.0f, 1.0f, 0.06283186f, 1));
        if (rest < 0.017453292f) {
            sound_stop_by_index(0, moby);
            func_00474368(moby, 1, -1);
        }
        if (rest < 0.43633232f) {
            platform_hurt_and_burst(moby);
        }
        break;
    }
    case 9: {
        f32 rest;

        if (enterState(moby)) {
            moby->tint_color = 0xFF808080;
            sound_stop_by_index(1, moby);
        }
        hum(moby);
        rest = angle_approach_accel_pal(&moby->pitch, 0.0f, &vars->speed, 1.0f, 1.0f, 0.06283186f, -1);
        if (fabs_asm(rest) < 0.017453292f) {
            sound_stop_by_index(0, moby);
            func_00474368(moby, 1, -1);
        }
        break;
    }
    }
}
