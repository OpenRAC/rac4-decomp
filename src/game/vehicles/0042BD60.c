/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef union {
    vu0_q q;
    struct {
        f32 x, y, z, w;
    } v;
} Point;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x10];
    f32 f24;
    u8 pad28[0x1C];
    u16 f44;
    u8 f46;
} Class;

typedef struct Vars Vars;

typedef struct Moby {
    u8 pad0[0xC];
    f32 fC;
    Point f10;
    u8 f20;
    u8 pad21[3];
    Class *f24;
    u8 pad28[4];
    u8 f2C;
    u8 pad2D[7];
    u16 f34;
    u8 pad36[0x34];
    u16 f6A;
    u8 pad6C[4];
    f32 f70;
    u8 pad74[0x24];
    s32 f98;
    u8 pad9C[0x10];
    Vars *fAC;
    u8 padB0[0xC];
    s16 fBC;
    u8 fBE;
    u8 padBF[0x31];
    vu0_q fF0;
} Moby;

typedef struct {
    f32 f0;
    s32 f4;
    u8 pad8[0x54];
    Moby *f5C;
    u8 pad60[0x70];
    f32 fD0;
    f32 fD4;
    f32 fD8;
    f32 fDC;
    u8 padE0[0x40];
    vu0_q f120;
} Motion;

typedef struct {
    f32 f0;
    u8 pad4[0x14];
    s32 f18;
    u8 pad1C[8];
    s16 f24;
    u8 pad26[0x20];
    u8 f46;
} Target;

struct Vars {
    u8 pad0[0x50];
    f32 f50;
    u8 pad54[0x26];
    s16 f7A;
    u8 pad7C[0x1A];
    u8 f96;
    u8 pad97[0x61];
    s32 fF8;
    u8 padFC[0xB4];
    f32 f1B0;
    f32 f1B4;
    u8 pad1B8[0xC];
    f32 f1C4;
    s32 f1C8;
    u8 pad1CC[0x34];
    vu0_q f200;
    u8 pad210[0x90];
    Moby *f2A0;
    s32 f2A4;
    f32 f2A8;
    f32 f2AC;
    s32 f2B0;
    s32 f2B4;
    s32 f2B8;
    s32 f2BC;
    Moby *f2C0;
    u8 pad2C4[0xC];
    vu0_q f2D0;
};

typedef struct {
    u8 pad0[0x1A4];
    s32 f1A4;
} Pad;

typedef struct Rider Rider;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Rider *, s32, s32, s32, s32);
    u8 pad40[0xC];
    s32 (*f4C)(Rider *);
} RiderMethods;

struct Rider {
    s32 f0;
    u8 pad4[0x10];
    RiderMethods *f14;
    u8 pad18[0x28];
    vu0_q f40;
    u8 pad50[0x50];
    Point fA0;
    Point fB0;
    u8 padC0[0x70];
    vu0_q f130;
    u8 pad140[0x18C];
    f32 f2CC;
    u8 pad2D0[0xCC];
    s16 f39C;
    u8 pad39E[0x15D2];
    u8 f1970[0x18C];
    f32 f1AFC;
    u8 pad1B00[0xB6D];
    u8 f266D;
    u8 f266E;
    u8 pad266F[0x781];
    s32 f2DF0;
    u8 pad2DF4[0x2C];
    f32 f2E20;
    u8 pad2E24[0xCC];
    Moby *f2EF0;
    u8 pad2EF4[0xC];
    Pad *f2F00;
    u8 pad2F04[0xC];
    s32 f2F10;
    u8 pad2F14[0x10];
    f32 f2F24;
};

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *f1C;
} Sound;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
    s32 f24;
    u8 pad28[0x14];
    Moby *f3C;
} Hit;

extern s32 game_frame_count;
extern s32 is_online_game;
extern f32 level_death_height;
extern Rider *hero_list[];
extern Hit damage_queue[];
typedef struct {
    u8 pad0[0xA8];
    u8 fA8[10];
    u8 padB2[0x100];
} Session;

extern Session D_00171D38;

f32 D_0021E858 = 3.0f;
f32 D_0021E85C = 0.25f;

extern void func_0042EB18(Moby *, s32, s32);
extern void func_0042EDD8(Moby *, s32);
extern void func_0042F520(Moby *);
extern void func_0042F638(Moby *);
extern void func_0042F7A8(Moby *);
extern void func_0042F918(Moby *);
extern void func_0042FC88(Moby *);
extern s32 timer_tick(s32 *);
extern s32 func_00453538(u16 *);
extern Sound *sound_from_handle(s16);
extern void func_00457D08(void *, vu0_q *, f32, f32);
extern void moby_delete(Moby *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern void moby_set_state(Moby *, u8, s32);
extern void shadow_blob_add(Moby *, f32, f32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 lerp_float(f32, f32, f32);
extern Motion *func_004765F0(Moby *);
extern Target *func_00476690(Moby *);
extern void moby_set_tint(Moby *, s32, s32, void *);
extern void moby_update_tint(Moby *, s32);
extern Moby *target_find_nearest(vu0_q, s32, f32, f32, f32, f32);
extern void func_00480EC8(Moby *, vu0_q, f32);
extern s32 func_00480F40(Moby *);
extern s32 moby_start_action(Moby *, s32, void *, s32, s32, s32, f32);
extern s32 moby_stop_action(Moby *, s32, s32);
extern void moby_resolve_hit_damage(Moby *, f32 *, Hit *);
extern s32 moby_get_action(Moby *);
extern void func_00484710(Moby *, s32, s32);
extern void moby_motion_update(Moby *);
extern s32 func_00488828(Moby *);
extern void func_00496E78(s32, u32, s32);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 func_00510CA8(Moby *);
extern void hero_read_stick_movement(Rider *, s32, f32);
extern void hero_turn_to_heading(Rider *, s32, f32, f32, f32);
extern void hero_approach_speed(Rider *, f32, f32);
extern void hero_set_velocity_from_speed(Rider *, f32);
extern void func_0051C940(Rider *, s32);
extern u8 *func_0053C920(Rider *, s32, s32, s32);
extern s32 func_0053C9F0(Rider *, s32, s32);
extern void guber_event_write(u8 *, u8 *, s32);

/* True the first time a state runs. */
static inline s32 entered(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static inline s32 playing(Moby *moby, s16 handle) {
    s32 on = 0;
    Sound *sound = sound_from_handle(handle);

    if (sound != 0) {
        if (moby == sound->f1C) {
            on = sound->f10 != 0;
        }
    }
    return on;
}

static inline Hit *findHit(Moby *moby) {
    if (moby->f2C == 0xFF || (&damage_queue[moby->f2C])->f3C != moby) {
        return 0;
    }
    return moby_damage_get(moby, 0x400C00, 0);
}

static inline s32 stranded(Rider *rider, f32 z, f32 height) {
    s32 out = 0;

    if (z < height && rider->f2CC > 2.0f) {
        out = !rider->f266E;
    }
    return out;
}

static inline void sendTime(u8 *message, Vars *vars) {
    u8 value;

    value = 0xFF;
    guber_event_write(message, &value, 1);
    value = vars->f2A4;
    guber_event_write(message, &value, 1);
}

static inline s32 nearFloor(f32 z, f32 floor, f32 margin) {
    s32 out = z - margin <= floor;

    return out;
}

/* Length. */
static __inline__ f32 vu0_length(vu0_q v) {
    vu0_q product, weight, sum, root;
    vu0_q saved[2];

    weight = vu0_ones();
    product = vu0_square(v);
    sum = vu0_sum_slot_xyz(product, weight, &saved[0]);
    root = vu0_sqrt(sum, saved);
    return vu0_read_x(root);
}

/* Squared length over the ground. */
static __inline__ f32 vu0_ground2(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xy(vu0_mul(v, v));

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Squared length. */
static __inline__ f32 vu0_length2(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_dot_xyz(v, v);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Point out from the origin at an angle, keeping w. */
static __inline__ void aim(vu0_q *out, vu0_q lanes, f32 length) {
    f32 s[2];
    f32 a, b;

    vu0_lanes_xy(lanes, s);
    a = s[0] * length;
    b = s[1] * length;
    *out = vu0_set_xyz(*out, vu0_pack(vu0_pair_floats(b, a), vu0_pair_const(0, 0)));
}

/* Move a point. */
static __inline__ void offset(vu0_q *p, vu0_q by) {
    *p = vu0_add_xyz(*p, by);
}

/* Update a vehicle: its rider's controls and damage, then the state it is in, with or without a rider. */
void func_0042BD60(Moby *moby) {
    Vars *vars;
    Rider *rider;
    Sound *sound;
    s32 vf15;
    f32 height;
    f32 z;
    f32 line;
    s32 i;

    vars = moby->fAC;
    rider = 0;
    if (vars->f2B4 >= 0) {
        rider = hero_list[vars->f2B4];
    }
    if (vars->f2B0 > 0) {
        func_0042EB18(moby, vars->f2B0 == 2, vars->f2B0 == 3);
        return;
    }
    if (rider != 0 && moby->f20 != 0x11) {
        Motion *motion;

        if (rider->f266D) {
            func_00496E78(rider->f14->f4C(rider), 1, 0);
            if ((game_frame_count & 0xF) == (((s32)moby >> 8) & 0xF) && vars->f2A4 > 180) {
                s32 kind = 5;

                switch (moby->fBC) {
                case 0x2692:
                    kind = 8;
                    break;
                case 0x1BC3:
                    kind = 7;
                    break;
                case 0x10E:
                    kind = 9;
                    break;
                case 0xE7D:
                    kind = 5;
                    break;
                }
                if (!func_0053C9F0(rider, 5, 0) && !func_0053C9F0(rider, 7, 0) && !func_0053C9F0(rider, 8, 0)
                    && !func_0053C9F0(rider, 9, 0)) {
                    u8 *message = func_0053C920(rider, kind, 0, 0);

                    sendTime(message, vars);
                }
            }
        }
        hero_read_stick_movement(rider, 0, D_0021E858 * 0.016666668f);
        hero_turn_to_heading(rider, 0, 0.05f, 0.25f, 0.116355293f);
        hero_approach_speed(rider, D_0021E85C * 0.010277778f, D_0021E85C * 0.008333334f);
        hero_set_velocity_from_speed(rider, 99999.0f);
        motion = func_004765F0(moby);
        if (motion != 0) {
            *(s32 *)&motion->f0 = 0;
            motion->fD4 = rider->fB0.v.z;
        }
        rider->fA0.q = moby->f10.q;
        func_0051C940(rider, 1);
        if (rider->f2E20 <= 0.0f || (line = level_death_height, z = rider->fA0.v.z, (u8)stranded(rider, z, line))) {
            moby_set_state(moby, 4, -1);
        } else {
            moby_set_state(moby, 0x10, -1);
        }
    }
    if ((((u8)moby->f34 ^ 1) & 1) && moby->f20 != 4 && moby->f20 != 0x11) {
        Hit *hit;
        f32 damage;

        if (moby->fBC == 0x2692 && rider == 0) {
            Moby *target = vars->f2C0 = target_find_nearest(moby->f10.q, 0, 1.5707964f, 7.5f, -1.0f, -1.0f);
            if (target != 0 && target->f24 != 0 && target->f24->f46 == 5 && (target->f34 & 0x1000)) {
                moby_set_state(moby, 10, -1);
            }
        }
        if (moby->fBC == 0xE7D && rider == 0) {
            Moby *target = vars->f2C0 = target_find_nearest(moby->f10.q, 0, 1.5707964f, 7.5f, -1.0f, -1.0f);
            if (target != 0 && target->f24 != 0 && target->f24->f46 == 5 && (target->f34 & 0x1000)) {
                moby_set_state(moby, 15, -1);
            }
        }
        if (vars->f1C8 >= 0 && ((vars->fF8 >> vars->f1C8) & 1)) {
            u8 low;

            height = 0.1f;
            z = vars->f1C4;
            low = nearFloor(moby->f10.v.z, z, height);

            if (low) {
                moby_set_state(moby, 4, -1);
            }
        }
        if (timer_tick(&vars->f2A4)) {
            if (rider != 0) {
                moby_set_state(moby, 5, -1);
            } else {
                moby_set_state(moby, 4, -1);
            }
        } else if (vars->f2A4 <= 180) {
            if (!playing(moby, vars->f2B8)) {
                switch (moby->fBC) {
                case 0xE7D:
                    vars->f2B8 = sound_play_moby(3, 4, moby);
                    break;
                case 0x1BC3:
                    vars->f2B8 = sound_play_moby(2, 4, moby);
                    break;
                case 0x10E:
                    vars->f2B8 = sound_play_moby(7, 4, moby);
                    break;
                case 0x2692:
                    vars->f2B8 = sound_play_moby(6, 4, moby);
                    break;
                }
            }
            moby_set_tint(moby, 3, 0x80008080, 0);
        }
        hit = findHit(moby);
        damage = 0.0f;
        if (rider != 0) {
            moby_resolve_hit_damage(rider->f2EF0, &damage, hit);
        } else {
            moby_resolve_hit_damage(moby, &damage, hit);
            if (vars->f7A > 0) {
                damage = 0.0f;
            }
        }
        if (hit != 0 && damage > 0.0f) {
            if (rider != 0) {
                if (rider->f39C != 0) {
                    damage = 0.0f;
                } else if (hit->f24 & 0x400) {
                    damage = 0.0f;
                } else {
                    rider->f2E20 = 0.0f;
                    vars->f50 = 0.0f;
                }
            } else {
                Target *target;

                vars->f50 -= damage;
                moby_set_tint(moby, 1, 0, 0);
                target = func_00476690(vars->f2A0);
                if (target != 0) {
                    target->f0 = vars->f50;
                    target->f24 = 1;
                    target->f18 = hit->f20;
                    target->f46 = vars->f96;
                }
            }
            if (vars->f50 <= 0.0f) {
                moby_set_state(moby, 4, -1);
            }
        }
        moby->f2C = 0xFF;
        moby_update_tint(moby, 0);
        if (moby->fBC == 0x2692 && vars->f2BC != 0) {
            func_0042FC88(moby);
        }
    }
    switch (moby->f20) {
    case 16: {
            f32 speed;
            s32 turning;
            s32 mode;
            vu0_q step;

            if (rider == 0) {
                moby_set_state(moby, 4, -1);
                break;
            }
            speed = vu0_length(rider->f130);
            step = vu0_scale_xyz(rider->f130, vu0_const_x(0x42F00000));
            turning = 0;
            mode = moby_get_action(moby);
            switch (moby->fBC) {
            case 0xE7D:
                if (speed > 0.01f) {
                    turning = 1;
                    func_00480EC8(moby, vu0_add_xyz(moby->f10.q, step), speed);
                    if (mode == 2 || mode == 3) {
                        moby_stop_action(moby, mode, 0);
                    }
                } else {
                    func_00480F40(moby);
                }
                if (mode != 2 && mode != 3 && mode != 5) {
                    if (rider->f2F00->f1A4 & 0x40) {
                        moby_start_action(moby, 5, 0, 0, 0, 0, 0.0f);
                    } else if ((rider->f2F00->f1A4 & 0x80) && !turning) {
                        moby_start_action(moby, 2, 0, 0, 0, 0, 0.0f);
                    } else if ((rider->f2F00->f1A4 & 0x20) && !turning) {
                        moby_start_action(moby, 3, 0, 0, 0, 0, 0.0f);
                    }
                }
                break;
            case 0x2692:
                if (speed > 0.01f) {
                    turning = 1;
                    func_00480EC8(moby, vu0_add_xyz(moby->f10.q, step), speed);
                    if (mode == 2 || mode == 3) {
                        moby_stop_action(moby, mode, 0);
                    }
                } else {
                    func_00480F40(moby);
                }
                if (mode != 2 && mode != 3 && mode != 4) {
                    if (rider->f2F00->f1A4 & 0x40) {
                        moby_start_action(moby, 4, 0, 0, 0, 0, 0.0f);
                    } else if ((rider->f2F00->f1A4 & 0x80) && !turning) {
                        moby_start_action(moby, 2, 0, 0, 0, 0, 0.0f);
                    } else if ((rider->f2F00->f1A4 & 0x20) && !turning) {
                        moby_start_action(moby, 3, 0, 0, 0, 0, 0.0f);
                    }
                }
                break;
            case 0x1BC3:
                if (speed > 0.01f) {
                    turning = 1;
                    func_00480EC8(moby, vu0_add_xyz(moby->f10.q, step), speed);
                    if (mode == 2 || mode == 3) {
                        moby_stop_action(moby, mode, 0);
                    }
                } else {
                    func_00480F40(moby);
                }
                if (mode != 2 && mode != 3 && mode != 4) {
                    if (rider->f2F00->f1A4 & 0x40) {
                        moby_start_action(moby, 4, 0, 0, 0, 0, 0.0f);
                    } else if ((rider->f2F00->f1A4 & 0x80) && !turning) {
                        moby_start_action(moby, 2, 0, 0, 0, 0, 0.0f);
                    } else if ((rider->f2F00->f1A4 & 0x20) && !turning) {
                        moby_start_action(moby, 3, 0, 0, 0, 0, 0.0f);
                    }
                }
                break;
            case 0x10E:
                if (speed > 0.01f) {
                    turning = 1;
                    func_00480EC8(moby, vu0_add_xyz(moby->f10.q, step), speed);
                    if (mode == 5 || mode == 3) {
                        moby_stop_action(moby, mode, 0);
                    }
                } else {
                    func_00480F40(moby);
                }
                if (mode != 5 && mode != 3 && mode != 4) {
                    if (rider->f2F00->f1A4 & 0x40) {
                        moby_start_action(moby, 4, 0, 0, 0, 0, 0.0f);
                    } else if ((rider->f2F00->f1A4 & 0x80) && !turning) {
                        moby_start_action(moby, 5, 0, 0, 0, 0, 0.0f);
                    } else if ((rider->f2F00->f1A4 & 0x20) && !turning) {
                        moby_start_action(moby, 3, 0, 0, 0, 0, 0.0f);
                    }
                }
                break;
            }
            break;
        }
    case 0:
        if (entered(moby)) {
            moby->f6A = rand_int(0x14, 0x3C);
        }
        if (func_00453538(&moby->f6A)) {
            if (moby->fBC == 0x1BC3) {
                switch (rand_below(3)) {
                case 0:
                    moby_set_state(moby, 1, -1);
                    break;
                case 1:
                case 2:
                    moby->f6A = rand_int(0xB4, 0x1A4);
                    moby_start_action(moby, 1, 0, 0, 0, 0, 0.0f);
                    break;
                }
            } else {
                switch (rand_below(5)) {
                case 0:
                    moby_set_state(moby, 1, -1);
                    break;
                case 1:
                case 2:
                    moby->f6A = rand_int(0xB4, 0x1A4);
                    moby_start_action(moby, 1, 0, 0, 0, 0, 0.0f);
                    break;
                case 3:
                case 4:
                    moby->f6A = rand_int(0xB4, 0x1A4);
                    moby_start_action(moby, 3, 0, 0, 0, 0, 0.0f);
                    break;
                }
            }
        }
        func_00480F40(moby);
        if (moby_get_action(moby) == 0) {
            Rider *other;

            for (i = 0, other = hero_list[0]; i < 10; other = hero_list[++i]) {
                if (other != 0) {
                    f32 range = 5.0f;
                    f32 distance = vu0_ground2(vu0_sub_xyz(other->fA0.q, moby->f10.q));

                    range *= range;
                    if (distance < range) {
                        vu0_q away;

                        away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->fA0.q), 15.0f);
                        vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
                        moby_set_state(moby, 2, -1);
                        break;
                    }
                }
            }
        }
        break;
    case 1:
        if (entered(moby)) {
            aim(&vars->f2D0, vu0_call_c60(rand_angle(), vf15), 5.0f);
            vars->f2D0 = vu0_add_xyz(vars->f2D0, moby->f10.q);
            moby_start_action(moby, 4, 0, 0, 0, 0, 0.0f);
        }
        func_00480EC8(moby, vars->f2D0, 0.016666668f);
        if (func_004765F0(moby)->fDC == 0.0f && func_004765F0(moby)->fD8 == 0.0f) {
            moby_stop_action(moby, 4, 0);
        }
        if (func_004765F0(moby)->f4 & 0x200) {
            moby_set_state(moby, 4, -1);
            return;
        }
        if (func_004765F0(moby)->f4 & 4) {
            moby_stop_action(moby, 4, 0);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (entered(moby)) {
            moby_start_action(moby, 4, 0, 0, 0, 0, 0.0f);
        }
        func_00480EC8(moby, vars->f2D0, 0.020833334f);
        if (func_004765F0(moby)->fDC == 0.0f && func_004765F0(moby)->fD8 == 0.0f) {
            moby_stop_action(moby, 4, 0);
        }
        if ((func_004765F0(moby)->f4 & 0x200) && is_online_game != 1) {
            moby_set_state(moby, 4, -1);
        } else if (func_004765F0(moby)->f4 & 4) {
            if (moby->fBC == 0x1BC3) {
                func_0042F520(moby);
            }
            moby_stop_action(moby, 4, 0);
            moby_set_state(moby, 0, -1);
        }
        break;
    case 3:
        if (!func_00488828(moby)) {
            break;
        }
        if (entered(moby)) {
            moby_start_action(moby, 2, 0, 0, 0, 0, 0.0f);
            moby->f6A = rand_int(0x28, 0x78);
            if (moby->fBC == 0x1BC3) {
                func_0042F520(moby);
            }
        }
        func_00480F40(moby);
        if (func_00453538(&moby->f6A)) {
            moby_stop_action(moby, 2, 0);
            if (moby->fBC == 0x1BC3) {
                func_0042F520(moby);
            }
            moby_set_state(moby, 0, -1);
        }
        {
            s32 j;
            Rider *other;

            for (j = 0, other = hero_list[0]; j < 10; other = hero_list[++j]) {
                if (other != 0) {
                    f32 range = 5.0f;
                    f32 distance = vu0_ground2(vu0_sub_xyz(other->fA0.q, moby->f10.q));

                    range *= range;
                    if (distance < range) {
                        vu0_q away;

                        moby_stop_action(moby, 2, 0);
                        away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->fA0.q), 15.0f);
                        vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
                        moby_set_state(moby, 2, -1);
                        break;
                    }
                }
            }
        }
        break;
    case 15:
        if (entered(moby)) {
            moby_start_action(moby, 5, 0, 0, 0, 0, 0.0f);
        }
        if (vars->f2C0 == 0) {
            moby_set_state(moby, 4, -1);
            return;
        }
        func_00480EC8(moby, vars->f2C0->f10.q, 0.0625f);
        if (func_004765F0(moby)->fDC == 0.0f && func_004765F0(moby)->fD8 == 0.0f) {
            moby_stop_action(moby, 5, 0);
        }
        if (func_004765F0(moby)->f4 & 0x200) {
            moby_set_state(moby, 4, -1);
            return;
        }

        if (rider == 0 && vu0_length2(vu0_sub_xyz(vars->f2C0->f10.q, moby->f10.q)) < 9.0f) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 11:
        if (!func_00488828(moby)) {
            break;
        }
        if (entered(moby)) {
            moby_start_action(moby, 3, 0, 0, 0, 0, 0.0f);
            moby->f6A = rand_int(0x28, 0x78);
        }
        if (func_00453538(&moby->f6A)) {
            moby_stop_action(moby, 3, 0);
            moby_set_state(moby, 12, -1);
        }
        func_00480F40(moby);
        {
            Rider *other;

            for (i = 0, other = hero_list[0]; i < 10; other = hero_list[++i]) {
                if (other != 0) {
                    f32 range = 5.0f;
                    f32 distance = vu0_ground2(vu0_sub_xyz(other->fA0.q, moby->f10.q));

                    range *= range;
                    if (distance < range) {
                        vu0_q away;

                        moby_stop_action(moby, 3, 0);
                        away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->fA0.q), 15.0f);
                        vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
                        moby_set_state(moby, 13, -1);
                        break;
                    }
                }
            }
        }
        break;
    case 12:
        if (entered(moby)) {
            moby->f6A = rand_int(0x1E, 0x50);
        }
        func_00480F40(moby);
        if (func_00453538(&moby->f6A)) {
            switch (rand_below(6)) {
            case 2:
            case 3:
                moby_start_action(moby, 1, 0, 0, 0, 0, 0.0f);
            case 0:
            case 1:
                moby_set_state(moby, 14, -1);
                break;
            case 4:
            case 5:
                moby_start_action(moby, 4, 0, 0, 0, 0, 0.0f);
                moby_set_state(moby, 14, -1);
                break;
            }
        }
        {
            Rider *other;

            for (i = 0, other = hero_list[0]; i < 10; other = hero_list[++i]) {
                if (other != 0) {
                    f32 range = 5.0f;
                    f32 distance = vu0_ground2(vu0_sub_xyz(other->fA0.q, moby->f10.q));

                    range *= range;
                    if (distance < range) {
                        vu0_q away;

                        away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->fA0.q), 15.0f);
                        vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
                        moby_set_state(moby, 13, -1);
                        break;
                    }
                }
            }
        }
        break;
    case 13:
        if (entered(moby)) {
            moby_start_action(moby, 5, 0, 0, 0, 0, 0.0f);
            vars->f2BC = 1;
        }
        func_00480EC8(moby, vars->f2D0, 0.050000004f);
        if (func_004765F0(moby)->fDC == 0.0f && func_004765F0(moby)->fD8 == 0.0f) {
            moby_stop_action(moby, 5, 0);
        }
        if (func_004765F0(moby)->f4 & 0x200) {
            moby_set_state(moby, 4, -1);
            return;
        }
        if (func_004765F0(moby)->f4 & 4) {
            moby_stop_action(moby, 5, 0);
            moby_set_state(moby, 12, -1);
        }
        break;
    case 14:
        if (entered(moby)) {
            aim(&vars->f2D0, vu0_call_c60(rand_angle(), vf15), 5.0f);
            vars->f2D0 = vu0_add_xyz(vars->f2D0, moby->f10.q);
            moby_start_action(moby, 5, 0, 0, 0, 0, 0.0f);
        }
        func_00480EC8(moby, vars->f2D0, 0.016666668f);
        if (func_004765F0(moby)->fDC == 0.0f && func_004765F0(moby)->fD8 == 0.0f) {
            moby_stop_action(moby, 5, 0);
        }
        if (func_004765F0(moby)->f4 & 0x200) {
            moby_set_state(moby, 4, -1);
            return;
        }
        if (func_004765F0(moby)->f4 & 4) {
            moby_stop_action(moby, 5, 0);
            moby_set_state(moby, 11, -1);
        }

        {
            Rider *other;

            for (i = 0, other = hero_list[0]; i < 10; other = hero_list[++i]) {
                if (other != 0) {
                    f32 range = 5.0f;
                    f32 distance = vu0_ground2(vu0_sub_xyz(other->fA0.q, moby->f10.q));

                    range *= range;
                    if (distance < range) {
                        vu0_q away;

                        away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->fA0.q), 15.0f);
                        vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
                        moby_set_state(moby, 13, -1);
                        break;
                    }
                }
            }
        }
        break;
    case 10:
        if (entered(moby)) {
            moby_start_action(moby, 4, 0, 0, 0, 0, 0.0f);
            vars->f2BC = 1;
        }
        if (vars->f2C0 == 0) {
            moby_set_state(moby, 4, -1);
            return;
        }
        func_00480EC8(moby, vars->f2C0->f10.q, 0.0625f);
        if (func_004765F0(moby)->fDC == 0.0f && func_004765F0(moby)->fD8 == 0.0f) {
            moby_stop_action(moby, 4, 0);
        }
        if (func_004765F0(moby)->f4 & 0x200) {
            moby_set_state(moby, 4, -1);
            return;
        }

        if (rider == 0 && vu0_length2(vu0_sub_xyz(vars->f2C0->f10.q, moby->f10.q)) < 9.0f) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 6:
        if (!func_00488828(moby)) {
            break;
        }
        if (entered(moby)) {
            moby_start_action(moby, 2, 0, 0, 0, 0, 0.0f);
            moby->f6A = rand_int(0x28, 0x78);
        }
        if (func_00453538(&moby->f6A)) {
            moby_stop_action(moby, 2, 0);
            moby_set_state(moby, 7, -1);
        }
        func_00480F40(moby);
        {
            Rider *other;

            for (i = 0, other = hero_list[0]; i < 10; other = hero_list[++i]) {
                if (other != 0) {
                    f32 range = 5.0f;
                    f32 distance = vu0_ground2(vu0_sub_xyz(other->fA0.q, moby->f10.q));

                    range *= range;
                    if (distance < range) {
                        vu0_q away;

                        moby_stop_action(moby, 2, 0);
                        away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->fA0.q), 15.0f);
                        vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
                        moby_set_state(moby, 8, -1);
                        break;
                    }
                }
            }
        }
        break;
    case 7:
        if (entered(moby)) {
            moby->f6A = rand_int(0x1E, 0x50);
        }
        func_00480F40(moby);
        if (func_00453538(&moby->f6A)) {
            switch (rand_below(6)) {
            case 2:
            case 3:
                moby_start_action(moby, 1, 0, 0, 0, 0, 0.0f);
            case 0:
            case 1:
                moby_set_state(moby, 9, -1);
                break;
            case 4:
            case 5:
                moby_start_action(moby, 3, 0, 0, 0, 0, 0.0f);
                moby_set_state(moby, 9, -1);
                break;
            }
        }
        {
            Rider *other;

            for (i = 0, other = hero_list[0]; i < 10; other = hero_list[++i]) {
                if (other != 0) {
                    f32 range = 5.0f;
                    f32 distance = vu0_ground2(vu0_sub_xyz(other->fA0.q, moby->f10.q));

                    range *= range;
                    if (distance < range) {
                        vu0_q away;

                        away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->fA0.q), 15.0f);
                        vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
                        moby_set_state(moby, 8, -1);
                        break;
                    }
                }
            }
        }
        break;
    case 8:
        if (entered(moby)) {
            moby_start_action(moby, 4, 0, 0, 0, 0, 0.0f);
            vars->f2BC = 1;
        }
        func_00480EC8(moby, vars->f2D0, 0.050000004f);
        if (func_004765F0(moby)->fDC == 0.0f && func_004765F0(moby)->fD8 == 0.0f) {
            moby_stop_action(moby, 4, 0);
        }
        if (func_004765F0(moby)->f4 & 0x200) {
            moby_set_state(moby, 4, -1);
            return;
        }
        if (func_004765F0(moby)->f4 & 4) {
            moby_stop_action(moby, 4, 0);
            moby_set_state(moby, 7, -1);
        }
        break;
    case 9:
        if (entered(moby)) {
            aim(&vars->f2D0, vu0_call_c60(rand_angle(), vf15), 5.0f);
            vars->f2D0 = vu0_add_xyz(vars->f2D0, moby->f10.q);
            moby_start_action(moby, 4, 0, 0, 0, 0, 0.0f);
        }
        func_00480EC8(moby, vars->f2D0, 0.016666668f);
        if (func_004765F0(moby)->fDC == 0.0f && func_004765F0(moby)->fD8 == 0.0f) {
            moby_stop_action(moby, 4, 0);
        }
        if (func_004765F0(moby)->f4 & 0x200) {
            moby_set_state(moby, 4, -1);
            return;
        }
        if (func_004765F0(moby)->f4 & 4) {
            moby_stop_action(moby, 4, 0);
            moby_set_state(moby, 6, -1);
        }

        {
            Rider *other;

            for (i = 0, other = hero_list[0]; i < 10; other = hero_list[++i]) {
                if (other != 0) {
                    f32 range = 5.0f;
                    f32 distance = vu0_ground2(vu0_sub_xyz(other->fA0.q, moby->f10.q));

                    range *= range;
                    if (distance < range) {
                        vu0_q away;

                        away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->fA0.q), 15.0f);
                        vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
                        moby_set_state(moby, 8, -1);
                        break;
                    }
                }
            }
        }
        break;
    case 5: {
            s32 fading = 0;

            sound = sound_from_handle(vars->f2B8);
            if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {
                sound_stop_handle(vars->f2B8);
                vars->f2B8 = -1;
            }
            if (entered(moby)) {
                Motion *motion;

                moby->f98 = 0;
                moby->f34 |= 0x41;
                if (!func_00510CA8(vars->f2A0)) {
                    vars->f2A0->f34 &= ~0x41;
                    vars->f2A0->f34 |= vars->f2A0->f24->f44 & 0x1000;
                    vars->f2A0->f98 = vars->f2A0->f24->f10;
                    vars->f2A0->f34 &= ~2;
                }
                vars->f2A0->f10.q = moby->f10.q;
                vars->f2A0->fF0 = moby->fF0;
                motion = func_004765F0(vars->f2A0);
                if (motion != 0) {
                    motion->fD4 = vars->f1B4;
                    motion->fD0 = vars->f1B0;
                    motion->f120 = vars->f200;
                    if (motion->f5C != 0) {
                        motion->f5C->f34 &= ~0x41;
                        motion->f5C->f34 |= motion->f5C->f24->f44 & 0x1000;
                        motion->f5C->f98 = motion->f5C->f24->f10;
                    }
                }
                moby_set_tint(vars->f2A0, 6, 0x80FFFFFF, 0);
                func_0042EDD8(moby, 0);
                if (rider != 0) {
                    if (rider->f266D) {
                        func_00496E78(rider->f14->f4C(rider), 1, 1);
                    }
                    rider->f2DF0 = 0;
                    rider->f14->f3C(rider, 0, 1, 0, 1);
                    rider->f2E20 = rider->f2F24;
                    if (D_00171D38.fA8[rider->f2F10] == 1) {
                        vu0_q target;

                        target = vu0_resize_copy(rider->f40, rider->f1AFC);
                        offset(&target, rider->fA0.q);
                        func_00457D08(rider->f1970, &target, rider->fB0.v.z, 0.0f);
                    }
                    moby_delete(moby);
                    return;
                }
                fading = 1;
                moby->f6A = 20;
                vars->f2AC = moby->fC / vars->f2A0->fC;
                height = vars->f2A8;
                vars->f2AC *= height;
            }
            if (func_00453538(&moby->f6A)) {
                moby_delete(moby);
                return;
            }
            {
                f32 t = moby->f6A / 20.0f;
                vars->f2A0->f70 = vars->f2A0->f24->f24 * lerp_float(vars->f2AC, vars->f2A8, 1.0f - t);
            }
            if (fading) {
                moby_motion_update(vars->f2A0);
            }
            break;
        }
    case 17:
        sound = sound_from_handle(vars->f2B8);
        if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {
            sound_stop_handle(vars->f2B8);
            vars->f2B8 = -1;
        }
        if (entered(moby)) {
            moby->f6A = 600;
        }
        if (func_00453538(&moby->f6A)) {
            moby_delete(moby);
        }
        return;
    case 4:
        sound = sound_from_handle(vars->f2B8);
        if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {
            sound_stop_handle(vars->f2B8);
            vars->f2B8 = -1;
        }
        if (!func_00510CA8(vars->f2A0)) {
            Target *target;
            Motion *motion;

            vars->f2A0->f34 &= ~2;
            target = func_00476690(vars->f2A0);
            if (target != 0) {
                *(s32 *)&target->f0 = 0;
            }
            motion = func_004765F0(vars->f2A0);
            if (motion != 0) {
                motion->fD4 = vars->f1B4;
                motion->fD0 = vars->f1B0;
                motion->f120 = vars->f200;
            }
            func_00484710(vars->f2A0, 0, 1);
        }
        vars->f2A0->f10.q = moby->f10.q;
        vars->f2A0->fF0 = moby->fF0;
        if (moby->fBC == 0xE7D) {
            func_0042F638(moby);
        } else if (moby->fBC == 0x1BC3 || moby->fBC == 0x10E) {
            func_0042F7A8(moby);
        } else {
            func_0042F918(moby);
        }
        return;
    }
    line = 50.0f;
    z = moby->f10.v.z;
    if (z < line) {
        moby_set_state(moby, 4, -1);
    }
    if ((((u8)moby->f34 ^ 1) & 1)) {
        moby_motion_update(moby);
        shadow_blob_add(moby, 0.75f, vars->f1C4);
    }
}
