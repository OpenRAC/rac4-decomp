/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct Moby Moby;
typedef struct Shape {
    char _p0[0x10];
    s32 f10;
    char _p14[0x10];
    f32 f24;
} Shape;
typedef struct Vars {
    char _p0[0x76];
    s16 down_frames;
    char _p78[0x98];
    vu0_q f110;
    char _p120[0x460];
    s32 max_height_percent;
    s32 max_radius_percent;
    char _p588[0xC];
    s32 f594;
    f32 radius;
    f32 height;
    f32 blend;
    char _p5A4[0x4];
    s16 sound_handle;
    u8 disabled;
    char _p5AB[1];
    Moby *attached;
} Vars;
struct Moby {
    char _p0[0x10];
    vu0_q f10;
    u8 f20;
    char _p21[3];
    Shape *f24;
    char _p28[0x3F];
    u8 f67;
    char _p68[2];
    u16 f6A;
    char _p6C[4];
    f32 f70;
    char _p74[0x24];
    s32 f98;
    char _p9C[0x10];
    Vars *fAC;
    char _pB0[0xE];
    u8 fBE;
};
typedef struct Sound {
    char _p0[0x10];
    u8 f10;
    char _p11[0xB];
    Moby *f1C;
} Sound;

s32 D_00222290 = 0;
extern s32 D_00222A98;
extern s32 D_00222B20;
extern u8 D_L01_003AB700[];
extern void func_L01_004DD978(Moby *);
extern void func_L01_00591C70(Moby *, s32);
extern Sound *sound_from_handle(s16);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void sound_stop_handle(s16);
extern void func_L01_004DDBF8(Moby *);
extern void func_L01_004DDB28(Moby *);
extern void func_L01_004DCDA0(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern s32 func_L01_005A0CF8(Moby *, s32, void *);
extern void func_0044E7C8(void *, Moby *, vu0_q, s32, s32, s32, s32, f32);
extern void moby_update_tint(Moby *, s32);
extern void moby_update_bounds(Moby *);

static inline s32 first_time(Moby *moby, s32 bit) {
    if ((moby->fBE ^ bit) & bit) {
        moby->fBE |= bit;
        return 1;
    }
    return 0;
}

static inline s32 sound_alive(Moby *moby, s16 handle) {
    s32 alive = 0;
    Sound *sound = sound_from_handle(handle);
    if (sound != 0 && moby == sound->f1C) {
        alive = sound->f10 != 0;
    }
    return alive;
}

static inline s32 first_time_in_mode(Moby *moby, s32 bit) {
    if (!(moby->fBE & bit)) {
        moby->fBE |= bit;
        return 1;
    }
    return 0;
}

// Runs one tick of a two-part device: it opens, idles, closes, waits, sounds its alarm, and its attached object follows.
void func_L01_004DC6B8(Moby *moby) {
    Vars *vars = moby->fAC;
    if (vars == 0) {
        return;
    }
    switch (moby->f20) {
    case 0:
        func_L01_004DD978(moby);
        return;
    case 1:
        if (first_time(moby, 1)) {
            vars->radius = 0.0f;
            vars->height = 0.0f;
            func_L01_00591C70(moby, 1);
            if (vars->attached != 0) {
                vars->attached->f98 = vars->attached->f24->f10;
            }
        }
        if (!sound_alive(moby, vars->sound_handle)) {
            vars->sound_handle = sound_play_moby(0, 4, moby);
        }
        func_L01_004DDBF8(moby);
        switch (moby->f67) {
        case 1:
            if (first_time_in_mode(moby, 0x20)) {
                vars->blend = 0.0f;
            }
            vars->blend += 0.05f;
            if (vars->blend >= 1.0f) {
                vars->blend = 1.0f;
                func_L01_00591C70(moby, 2);
            }
            vars->height = vars->blend * vars->max_height_percent / 100.0f;
            break;
        case 2:
            if (first_time_in_mode(moby, 0x20)) {
                vars->blend = 0.0f;
            }
            vars->blend += 0.05f;
            if (vars->blend >= 1.0f) {
                vars->blend = 1.0f;
                moby_set_state(moby, 2, -1);
            }
            vars->radius = vars->blend * vars->max_radius_percent / 100.0f;
            break;
        }
        func_L01_004DDB28(moby);
        callback_list_append(&D_00222A98, func_L01_004DCDA0, moby);
        if (vars->down_frames > 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (first_time(moby, 1)) {
            vars->radius = vars->max_radius_percent / 100.0f;
            vars->height = vars->max_height_percent / 100.0f;
        }
        func_L01_004DDB28(moby);
        callback_list_append(&D_00222A98, func_L01_004DCDA0, moby);
        func_L01_004DDBF8(moby);
        if (vars->down_frames > 0) {
            moby_set_state(moby, 3, -1);
        }
        if (!sound_alive(moby, vars->sound_handle)) {
            vars->sound_handle = sound_play_moby(0, 4, moby);
        }
        break;
    case 3:
        if (first_time(moby, 1)) {
            sound_stop_handle(vars->sound_handle);
            vars->sound_handle = -1;
            sound_play_moby(1, 0, moby);
            vars->blend = 0.0f;
        }
        vars->blend += 0.06666667f;
        if (vars->blend >= 1.0f) {
            vars->blend = 1.0f;
            vars->height = 0.0f;
            vars->radius = 0.0f;
            if (vars->disabled) {
                moby_set_state(moby, 6, -1);
            } else {
                moby_set_state(moby, 4, -1);
            }
            if (vars->attached != 0) {
                vars->attached->f98 = 0;
            }
        }
        vars->radius = vars->max_radius_percent * (1.0f - vars->blend) / 100.0f;
        vars->height = vars->max_height_percent * (1.0f - vars->blend) / 100.0f;
        func_L01_004DDB28(moby);
        callback_list_append(&D_00222A98, func_L01_004DCDA0, moby);
        break;
    case 4:
        if (first_time(moby, 1)) {
            vars->down_frames = 0x384;
        }
        if (!func_L01_005A0CF8(moby, 1, D_L01_003AB700)) {
            moby_set_state(moby, 5, -1);
        }
        if (D_00222290 != 0) {
            moby_set_state(moby, 1, -1);
            vars->down_frames = 0;
            D_00222290 = 0;
        }
        if (!sound_alive(moby, vars->sound_handle)) {
            vars->sound_handle = sound_play_moby(4, 4, moby);
        }
        break;
    case 5:
        if (first_time(moby, 1)) {
            vars->f594 = 0;
        }
        if (!sound_alive(moby, vars->sound_handle)) {
            vars->sound_handle = sound_play_moby(4, 4, moby);
        }
        if (moby->f6A == 0xF0) {
            sound_play_moby(2, 0, moby);
        }
        if (++moby->f6A == 0x12C) {
            sound_stop_handle(vars->sound_handle);
            vars->sound_handle = -1;
            moby_set_state(moby, 1, -1);
        }
        if (vars->down_frames > 0) {
            moby_set_state(moby, 4, -1);
        }
        func_0044E7C8(&D_00222B20, moby, 0, 0xFFFF, 0xFF804020, 2, 3, 1.0f);
        break;
    case 6:
        break;
    }
    moby_update_tint(moby, 0);
    vars->f110 = moby->f10;
    vars->f110 = vu0_add_z(vars->f110, vu0_float_x(vars->height + 1.0f));
    if (vars->attached != 0) {
        vars->attached->f10 = vars->f110;
        vars->attached->f70 = vars->attached->f24->f24 * vars->radius * 0.9f;
        moby_update_bounds(vars->attached);
    }
}
