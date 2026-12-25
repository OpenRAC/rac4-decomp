/* cflags: @divpad */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x104];
    s32 turn_seconds;
    u8 pad108;
    u8 f109;
    u8 f10A;
    u8 f10B;
    s32 hold_seconds;
    u8 pad110[4];
    s16 turn_frames_left;
    s16 back_frames_left;
    f32 start_yaw;
    f32 yaw_velocity;
    u8 pad120[4];
    s32 back_seconds;
    u8 f128;
} Vars4D82C0;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x47];
    u8 f68;
    u8 pad69[0x43];
    Vars4D82C0 *fAC;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF[0x39];
    f32 fF8;
} Moby4D82C0;

extern s32 func_L01_004D88A0(Moby4D82C0 *);
extern s32 func_L01_00626740(s32, Moby4D82C0 *);
extern void sound_stop_by_index(s32, Moby4D82C0 *);
extern void sound_play_class_on_moby(s32, s32, Moby4D82C0 *, s32);
extern void sound_play_moby(s32, s32, Moby4D82C0 *);
extern s32 timer_tick_short(s16 *);
extern void moby_set_state(Moby4D82C0 *, s32, s32);
extern void moby_set_tint(Moby4D82C0 *, s32, s32, s32);
extern void func_L01_00586440(Moby4D82C0 *, s32);
extern f32 angle_distance(f32, f32);
extern void func_L01_005A4648(Moby4D82C0 *);
extern void func_L01_005A4680(Moby4D82C0 *);
extern void moby_update_tint(Moby4D82C0 *, s32);
extern void func_L01_004D89B0(Moby4D82C0 *);
extern void func_L01_004D8AF0(Moby4D82C0 *, s32);

static inline s32 first_time_4D82C0(Moby4D82C0 *m) {
    if ((m->fBE ^ 1) & 1) {
        m->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Per-frame update of a moby that turns in yaw between a start angle and a turned position on
   timers measured in seconds: handles each state's sounds, timers and tint, then turns it. */
void func_L01_004D82C0(Moby4D82C0 *moby) {
    Vars4D82C0 *vars = moby->fAC;
    s32 done;

    if (vars == NULL) {
        if (moby->f20 == 0) {
            moby->f20++;
        }
        return;
    }
    if (func_L01_004D88A0(moby) != 0) {
        return;
    }

    done = 0;
    switch (moby->f20) {
        case 1:
            if (first_time_4D82C0(moby)) {
                if (moby->f68 == 2) {
                    if (vars->back_seconds == -1) {
                        vars->turn_frames_left = (s32)(vars->turn_seconds * 60.0f) - vars->back_frames_left;
                    } else {
                        f32 tot = (s32)(vars->back_seconds * 60.0f);
                        f32 len = (s32)(vars->turn_seconds * 60.0f);
                        f32 cur = vars->back_frames_left;
                        f32 r;
                        r = cur / tot;
                        vars->turn_frames_left = (s32)(len * (1.0f - r));
                    }
                } else if (moby->f68 == 5) {
                    vars->turn_frames_left = (s32)(vars->turn_seconds * 60.0f);
                }
                if (func_L01_00626740(0, moby) == 0) {
                    sound_stop_by_index(1, moby);
                    sound_play_class_on_moby(0, 4, moby, 0x2077);
                }
                if (0.0f < vars->yaw_velocity && timer_tick_short(&vars->turn_frames_left) && vars->f10B == 0) {
                    moby_set_state(moby, 4, -1);
                }
                break;
            }
            moby_set_state(moby, 2, -1);
        case 2:
        case 3:
            if (first_time_4D82C0(moby)) {
                sound_stop_by_index(0, moby);
                sound_play_class_on_moby(1, 4, moby, 0x2077);
                if (vars->back_seconds == -1) {
                    vars->back_frames_left = (s32)(vars->turn_seconds * 60.0f) - vars->turn_frames_left;
                } else {
                    f32 len = (s32)(vars->turn_seconds * 60.0f);
                    f32 tot = (s32)(vars->back_seconds * 60.0f);
                    f32 cur = vars->turn_frames_left;
                    f32 r;
                    r = cur / len;
                    vars->back_frames_left = (s32)(tot * (1.0f - r));
                }
            }
            if (vars->yaw_velocity < 0.0f && timer_tick_short(&vars->back_frames_left)) {
                moby_set_state(moby, (moby->f20 == 2) ? 5 : 6, -1);
            }
            break;
        case 4:
            if (first_time_4D82C0(moby)) {
                if (vars->f109 == 0) {
                    moby_set_tint(moby, 4, 0, 0);
                    sound_play_moby(3, 0, moby);
                }
                sound_stop_by_index(0, moby);
                sound_play_class_on_moby(2, 4, moby, 0x2077);
                if (vars->hold_seconds != -1) {
                    vars->back_frames_left = (s32)(vars->hold_seconds * 60.0f);
                }
                if (vars->f128 != 0) {
                    func_L01_00586440(moby, 1);
                }
            }
            if (vars->hold_seconds != -1 && timer_tick_short(&vars->back_frames_left)) {
                if (vars->back_seconds == -1) {
                    vars->back_frames_left = (s32)(vars->turn_seconds * 60.0f) - vars->turn_frames_left;
                } else {
                    f32 len = (s32)(vars->turn_seconds * 60.0f);
                    f32 tot = (s32)(vars->back_seconds * 60.0f);
                    f32 cur = vars->turn_frames_left;
                    f32 r;
                    r = cur / len;
                    vars->back_frames_left = (s32)(tot * (1.0f - r));
                }
                moby_set_state(moby, 2, -1);
            }
            break;
        case 5:
        case 6:
            if (angle_distance(moby->fF8, vars->start_yaw) < 0.017453292f) {
                sound_stop_by_index(1, moby);
            }
            done = 1;
            break;
    }

    if (moby->f20 == 4 || moby->f20 == 6) {
        func_L01_005A4648(moby);
    } else {
        func_L01_005A4680(moby);
    }
    if (moby->f20 != 6 || vars->f10A == 0) {
        moby_update_tint(moby, 0);
    }
    func_L01_004D89B0(moby);
    func_L01_004D8AF0(moby, done);
}
