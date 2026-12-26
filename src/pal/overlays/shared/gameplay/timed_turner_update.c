/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Vars {
    u8 _p0[0x104];
    s32 x104;
    u8 _p108;
    u8 x109;
    u8 x10A;
    u8 x10B;
    s32 x10C;
    u8 _p110[4];
    s16 x114;
    s16 x116;
    f32 x118;
    f32 x11C;
    u8 _p120[4];
    s32 x124;
    u8 x128;
} Vars;

extern s32 timer_tick_short(s16 *);
extern f32 angle_distance(f32, f32);
extern void sound_stop_by_index(s32, u8 *);
extern s32 sound_play_class_on_moby_pal(s32, s32, u8 *, s32);
extern s16 sound_play_moby_pal(s32, s32, u8 *);
extern void moby_set_tint(u8 *, s32, s32, s32);
extern void moby_update_tint(u8 *, s32);
extern void func_00474368(void *, s32, s32);
extern void moby_value_set(u8 *, s32);
extern s32 sound_voice_is_active(s32, u8 *);
extern s32 timed_turner_init(u8 *);
extern void timed_turner_update_color(u8 *);
extern void timed_turner_rotate(u8 *, s32);
extern s32 moby_enable_interaction(void *);
extern s32 moby_disable_interaction(const u8 *);

static inline s32 first_time(u8 *moby) {
    s32 first;
    u8 flags = moby[0xBE];
    if ((flags ^ 1) & 1) {
        first = 1;
        moby[0xBE] = flags | 1;
    } else {
        first = 0;
    }
    return first;
}

static inline s16 scaledA(Vars *v, s16 *other) {
    s32 a;
    s32 b;
    f32 r;

    if (v->x124 == -1) {
        return (s32)(v->x104 * 50.0f) - *other;
    }
    a = v->x124 * 50.0f;
    b = v->x104 * 50.0f;
    r = (f32)*other / (f32)a;
    return (f32)b * (1.0f - r);
}

static inline s16 scaledB(Vars *v, s16 *other) {
    s32 a;
    s32 b;
    f32 r;

    if (v->x124 == -1) {
        return (s32)(v->x104 * 50.0f) - *other;
    }
    b = v->x104 * 50.0f;
    a = v->x124 * 50.0f;
    r = (f32)*other / (f32)b;
    return (f32)a * (1.0f - r);
}

static inline void storeA(Vars *v, s16 *other) {
    s32 a;
    s32 b;
    f32 r;

    if (v->x124 == -1) {
        v->x114 = (s32)(v->x104 * 50.0f) - *other;
        return;
    }
    a = v->x124 * 50.0f;
    b = v->x104 * 50.0f;
    r = (f32)*other / (f32)a;
    v->x114 = (s16)((f32)b * (1.0f - r));
}

void timed_turner_update(u8 *moby) {
    Vars *vars = *(Vars **)(moby + 0xAC);
    s32 done;

    if (vars == NULL) {
        if (moby[0x20] == 0) {
            moby[0x20]++;
        }
        return;
    }
    if (timed_turner_init(moby) != 0) {
        return;
    }
    done = 0;
    switch (moby[0x20]) {
    case 1:
        if (first_time(moby)) {
            if (moby[0x68] == 2) {
                storeA(vars, &vars->x116);
            } else if (moby[0x68] == 5) {
                vars->x114 = vars->x104 * 50.0f;
            }
            if (sound_voice_is_active(0, moby) == 0) {
                sound_stop_by_index(1, moby);
                sound_play_class_on_moby_pal(0, 4, moby, 0x2077);
            }
            if (vars->x11C > 0.0f && timer_tick_short(&vars->x114) != 0 && vars->x10B == 0) {
                func_00474368(moby, 4, -1);
            }
            break;
        }
        func_00474368(moby, 2, -1);
    case 2:
    case 3:
        if (first_time(moby)) {
            sound_stop_by_index(0, moby);
            sound_play_class_on_moby_pal(1, 4, moby, 0x2077);
            vars->x116 = scaledB(vars, &vars->x114);
        }
        if (vars->x11C < 0.0f && timer_tick_short(&vars->x116) != 0) {
            func_00474368(moby, moby[0x20] == 2 ? 5 : 6, -1);
        }
        break;
    case 4:
        if (first_time(moby)) {
            if (vars->x109 == 0) {
                moby_set_tint(moby, 4, 0, 0);
                sound_play_moby_pal(3, 0, moby);
            }
            sound_stop_by_index(0, moby);
            sound_play_class_on_moby_pal(2, 4, moby, 0x2077);
            if (vars->x10C != -1) {
                vars->x116 = vars->x10C * 50.0f;
            }
            if (vars->x128 != 0) {
                moby_value_set(moby, 1);
            }
        }
        if (vars->x10C != -1 && timer_tick_short(&vars->x116) != 0) {
            vars->x116 = scaledB(vars, &vars->x114);
            func_00474368(moby, 2, -1);
        }
        break;
    case 5:
    case 6:
        if (angle_distance(*(f32 *)(moby + 0xF8), vars->x118) < 0.017453292f) {
            sound_stop_by_index(1, moby);
        }
        done = 1;
        break;
    }
    if (moby[0x20] == 4 || moby[0x20] == 6) {
        moby_disable_interaction(moby);
    } else {
        moby_enable_interaction(moby);
    }
    if (moby[0x20] != 6 || vars->x10A == 0) {
        moby_update_tint(moby, 0);
    }
    timed_turner_update_color(moby);
    timed_turner_rotate(moby, done);
}
