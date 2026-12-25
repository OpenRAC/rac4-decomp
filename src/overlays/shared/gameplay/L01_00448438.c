/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad000[0xE4];
    f32 fE4;
    u8 pad0E8[0xF0 - 0xE8];
    s16 mode;
    s16 fF2;
    f32 first_height;
    f32 second_height;
    u8 pad0FC[0x106 - 0xFC];
    u8 f106;
    f32 move_speed;
    s32 f10C;
    f32 f110;
    f32 f114;
    f32 f118;
    f32 f11C;
    u8 pad120[0x138 - 0x120];
    s16 f138;
    s16 shake_frames;
    s16 wait_frames;
    s16 timer;
    u8 pad140[0x160 - 0x140];
    vu0_q rest_position;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x60 - 0x21];
    u32 f60;
    u8 pad64[0xAC - 0x64];
    Vars *fAC;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF[0xF0 - 0xBF];
    f32 fF0;
} Moby;

typedef struct {
    u8 pad0[0x25CC];
    s32 f25CC;
} Hero;

extern s32 game_state[2];
extern s32 current_level;
extern s32 current_mission;
extern Hero *hero_pointers[];

extern s32 timer_tick_short(s16 *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, void *, f32, f32);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_approach_accel(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void moby_wobble(Moby *, f32 *, f32 *, f32, f32, f32);
extern void sound_stop_by_index(s32, void *);
extern s32 sound_play_moby(s32, s32, void *);
extern s32 func_L00_005A00F8(void);
extern void func_L00_005EE7E8(Moby *, f32 *, f32 *, f32, f32, f32);
extern s32 func_L01_004491B0(Moby *);
extern void func_L01_00449818(Moby *);
extern s32 func_L01_00449C08(void *);
extern s32 func_L01_00449C40(Moby *);
extern s32 func_L01_00449CE0(Moby *);
extern s32 func_L01_00449D80(Moby *);
extern s32 func_L01_00449E28(void *);
extern s32 func_L01_00449EC8(void *);
extern s32 func_L01_00449F60(void *);
extern s32 func_L01_0044A048(void *);
extern s32 func_L01_0044A0F0(Moby *);
extern s32 func_L01_00626740(s32, void *);

static __inline__ void get_z(f32 *z, vu0_q *v)
{
    *z = vu0_lane_z(*v);
}

/* Marks the state as begun; true the first time. */
static __inline__ s32 set_once(Moby *moby)
{
    s32 flags = moby->fBE;

    if ((flags ^ 1) & 1) {
        moby->fBE = flags | 1;
        return 1;
    }
    return 0;
}

static __inline__ void add_x(vu0_q *v, f32 x)
{
    *v = vu0_add_x(*v, vu0_float_x(x));
}

static __inline__ void add_y(vu0_q *v, f32 y)
{
    *v = vu0_add_y(*v, vu0_float_x(y));
}

static __inline__ void add_z(vu0_q *v, f32 z)
{
    *v = vu0_add_z(*v, vu0_float_x(z));
}

/* Keeps the sound of the moving platform going. */
static __inline__ void hum(Moby *moby)
{
    if (!func_L01_00626740(0, moby)) {
        if (game_state[0] == 1 || func_L00_005A00F8()) {
            sound_play_moby(0, 0x114, moby);
        } else {
            sound_play_moby(0, 4, moby);
        }
    }
}

/* Plays one of the platform's other sounds. */
static __inline__ void play(Moby *moby, s32 sound)
{
    if (game_state[0] == 1 || func_L00_005A00F8()) {
        sound_play_moby(sound, 0x110, moby);
    } else {
        sound_play_moby(sound, 0, moby);
    }
}

/* Runs a platform that hangs, turns over, drops and rises: first what its mode asks for, then the state it is in. */
void func_L01_00448438(Moby *moby)
{
    Vars *vars = moby->fAC;

    if (func_L01_00449C08(moby)) {
        return;
    }
    if (func_L01_004491B0(moby)) {
        return;
    }
    if ((current_level == 15 || current_level == 35) && current_mission == 3 && game_state[0] == 2) {
        return;
    }
    switch (vars->mode) {
    case 0:
        vars->fE4 = 0.0f;
        moby->f60 = vars->f138 == -1 ? 0xFF20FF20 : 0xFF106060;
        if (func_L01_00449EC8(moby)) {
            moby->f60 = 0xFF106060;
            break;
        }
        if (func_L01_00449C40(moby)) {
            break;
        }
        vars->fF2 = 0;
        if (func_L01_00449F60(moby)) {
            break;
        }
        if (vars->f10C == 0) {
            func_L00_005EE7E8(moby, &vars->f110, &vars->f114, 0.05f, 0.043633234f, vars->first_height);
            moby_wobble(moby, &vars->f118, &vars->f11C, 0.017453292f, 0.058177646f, 0.08726647f);
        }
        break;
    case 1:
        vars->fE4 = 10.0f;
        moby->f60 = 0xFF0000FF;
        if (func_L01_00449E28(moby)) {
            break;
        }
        if (func_L01_00449CE0(moby)) {
            break;
        }
        vars->fF2 = 0;
        if (vars->f10C == 0) {
            func_L00_005EE7E8(moby, &vars->f110, &vars->f114, 0.05f, 0.043633234f, vars->second_height);
        }
        break;
    case 2:
        vars->fE4 = 0.0f;
        moby->f60 = 0xFF20FF20;
        if (func_L01_00449EC8(moby)) {
            break;
        }
        if (func_L01_00449CE0(moby)) {
            break;
        }
        vars->fF2 = 0;
        func_L00_005EE7E8(moby, &vars->f110, &vars->f114, rand_range(0.025f, 0.05f), rand_range(75.0f, 150.0f) * 0.017453292f * 0.016666668f, vars->second_height);
        moby_wobble(moby, &vars->f118, &vars->f11C, 0.017453292f, rand_range(100.0f, 200.0f) * 0.017453292f * 0.016666668f, 0.08726647f);
        break;
    case 3:
        vars->fE4 = 0.0f;
        moby->f60 = 0xFF20FF20;
        if (func_L01_00449EC8(moby)) {
            break;
        }
        if (func_L01_00449D80(moby)) {
            break;
        }
        vars->fF2 = 0;
        func_L01_0044A048(moby);
        break;
    case 4:
        vars->fE4 = 10.0f;
        moby->f60 = 0xFF0000FF;
        if (func_L01_00449C40(moby)) {
            break;
        }
        if (func_L01_00449E28(moby)) {
            break;
        }
        vars->fF2 = 0;
        if (func_L01_0044A048(moby)) {
            break;
        }
        if (vars->f10C == 0) {
            func_L00_005EE7E8(moby, &vars->f110, &vars->f114, 0.05f, 0.043633234f, vars->first_height);
        }
        break;
    case 5:
        vars->fE4 = 0.0f;
        moby->f60 = 0x80C00000;
        if (func_L01_00449EC8(moby)) {
            break;
        }
        if (func_L01_00449C40(moby)) {
            break;
        }
        if (func_L01_0044A0F0(moby)) {
            break;
        }
        vars->fF2 = 0;
        if (func_L01_00449F60(moby)) {
            break;
        }
        if (vars->f10C == 0) {
            func_L00_005EE7E8(moby, &vars->f110, &vars->f114, 0.05f, 0.043633234f, vars->first_height);
            moby_wobble(moby, &vars->f118, &vars->f11C, 0.017453292f, 0.058177646f, 0.08726647f);
        }
        break;
    }
    if (vars->mode != 2 && vars->mode != 3) {
        func_L01_00449818(moby);
    }
    switch (moby->f20) {
    case 2: {
        f32 z, speed;

        if (set_once(moby)) {
            sound_stop_by_index(1, moby);
        }
        hum(moby);
        get_z(&z, &moby->f10);
        speed = math_approach_accel(&z, &vars->move_speed, vars->first_height, 0.0027777778f, 0.0027777778f, 0.050000004f);
        moby->f10 = vu0_set_z(moby->f10, vu0_load_x(z));
        if (fabs_asm(speed) <= 0.001f) {
            vars->f106 = 1;
            sound_stop_by_index(0, moby);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    case 3: {
        f32 z, speed;

        if (set_once(moby)) {
            sound_stop_by_index(1, moby);
        }
        hum(moby);
        get_z(&z, &moby->f10);
        speed = math_approach_accel(&z, &vars->move_speed, vars->second_height, 0.0027777778f, 0.0027777778f, 0.050000004f);
        moby->f10 = vu0_set_z(moby->f10, vu0_float_x(z));
        if (fabs_asm(speed) <= 0.001f) {
            vars->f106 = 1;
            sound_stop_by_index(0, moby);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    case 4: {
        f32 z, speed;

        if (set_once(moby)) {
            sound_stop_by_index(1, moby);
        }
        hum(moby);
        get_z(&z, &moby->f10);
        speed = math_approach_accel(&z, &vars->move_speed, vars->second_height - 3.0f, 0.0027777778f, 0.0027777778f, 0.050000004f);
        moby->f10 = vu0_set_z(moby->f10, vu0_float_x(z));
        if (fabs_asm(speed) <= 0.001f) {
            vars->f106 = 1;
            sound_stop_by_index(0, moby);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    case 5:
        if (set_once(moby)) {
            vars->timer = vars->shake_frames;
            moby->f10 = vars->rest_position;
            vars->fF2 = 1;
            play(moby, 2);
        }
        moby->f10 = vars->rest_position;
        add_x(&moby->f10, rand_range_signed(-0.05f, 0.05f));
        add_y(&moby->f10, rand_range_signed(-0.05f, 0.05f));
        add_z(&moby->f10, rand_range_signed(-0.05f, 0.05f));
        if (timer_tick_short(&vars->timer)) {
            moby->f10 = vars->rest_position;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6: {
        f32 z;

        if (set_once(moby)) {
            sound_stop_by_index(1, moby);
            vars->fF2 = 1;
        }
        if (vars->second_height == 0.0f) {
            vars->second_height = collision_ground_height(moby->f10, 0, moby, 0.5f, 64.0f);
        }
        get_z(&z, &moby->f10);
        math_approach_accel(&z, &vars->move_speed, vars->second_height - 3.0f, 0.011111111f, 0.011111111f, 0.33333334f);
        moby->f10 = vu0_set_z(moby->f10, vu0_float_x(z));
        if (fabs_asm(vec_z(moby->f10) - (vars->second_height - 3.0f)) < 0.1f) {
            moby_set_state(moby, 7, -1);
        }
        break;
    }
    case 7: {
        Hero *hero;
        s32 i;

        if (set_once(moby)) {
            sound_stop_by_index(1, moby);
            vars->timer = vars->wait_frames + rand_int(0, 30);
            vars->fF2 = 1;
        }
        if (timer_tick_short(&vars->timer)) {
            moby_set_state(moby, 2, -1);
        }
        for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
            if (hero != NULL && hero->f25CC == 0x92) {
                play(moby, 3);
                moby->f10 = vars->rest_position;
                moby_set_state(moby, 1, -1);
                break;
            }
        }
        break;
    }
    case 8: {
        f32 speed;

        hum(moby);
        speed = fabs_asm(angle_approach_accel(&moby->fF0, 3.1415927f, &vars->move_speed, 1.0f, 1.0f, 0.052359883f, 1));
        if (speed < 0.017453292f) {
            sound_stop_by_index(0, moby);
            moby_set_state(moby, 1, -1);
        }
        if (speed < 0.43633232f) {
            func_L01_00449818(moby);
        }
        break;
    }
    case 9:
        if (set_once(moby)) {
            moby->f60 = 0xFF808080;
            sound_stop_by_index(1, moby);
        }
        hum(moby);
        if (fabs_asm(angle_approach_accel(&moby->fF0, 0.0f, &vars->move_speed, 1.0f, 1.0f, 0.052359883f, -1)) < 0.017453292f) {
            sound_stop_by_index(0, moby);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
