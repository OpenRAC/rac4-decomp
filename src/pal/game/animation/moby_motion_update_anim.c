/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 f0;
    u8 f1;
} Lead;

typedef struct {
    u8 f0;
    u8 pad1[4];
    u8 f5;
    u8 f6;
    u8 pad7;
    s32 f8;
    f32 fC;
    f32 f10;
} Traits;

typedef struct {
    Lead *f0;
    Traits *f4;
} EntryInfo;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[7];
    EntryInfo *f18;
} Entry;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
    u8 pad28[0x20];
    Entry *f48[1];
} Class;

typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
} Player;

typedef struct {
    u8 pad0[0x24];
    Class *f24;
    u8 pad28[0x31 - 0x28];
    u8 f31;
    u8 pad32[0x44 - 0x32];
    f32 f44;
    f32 f48;
    u8 pad4C[4];
    Player *f50;
    u8 f54;
    u8 f55;
    u8 pad56[0x70 - 0x56];
    f32 f70;
    u8 pad74[0xC0 - 0x74];
    vu0_q fC0;
    vu0_q fD0;
} Moby;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[4];
    s32 fC;
    u8 pad10[0x20];
    u8 f30;
    u8 f31;
    u8 f32;
    u8 f33;
    u8 f34;
    u8 f35;
    u8 pad36[0x5C - 0x36];
    Moby *f5C;
    u8 pad60[8];
    f32 f68;
    u8 pad6C[0xB8 - 0x6C];
    f32 fB8;
    u8 padBC[4];
    f32 fC0;
    u8 padC4[0xD0 - 0xC4];
    f32 fD0;
    f32 fD4;
    f32 fD8;
    u8 padDC[0xF4 - 0xDC];
    s32 fF4;
    u8 padF8[0x104 - 0xF8];
    f32 f104;
    u8 pad108[8];
    f32 f110;
    f32 f114;
    u8 pad118[8];
    vu0_q f120;
} Context;

extern f32 func_00454208(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 func_00454448(f32, f32);
extern s32 func_00472E40(s32);
extern f32 func_0046C940(Moby *);
extern void func_00474148(Moby *, s32, s32, f32);
extern s32 func_00488A58__pal(Moby *, Context *, s32, s32, f32, f32);

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_dot_xyz(a, b);
    return vu0_read_x(saved[0]);
}

static __inline__ s32 faces_on(Context *data, s32 level, f32 gap) {
    s32 on = 0;

    if (level == 0 || length_xy(data->f120) <= 0.0f || gap < 1.2217305f) {
        on = 1;
    }
    return on;
}

static __inline__ s32 side_of(Moby *moby, Context *data, s32 level, f32 gap) {
    if ((u8)faces_on(data, level, gap)) {
        return 0;
    }
    if (gap < 2.3561945f) {
        return 0.0f < dot(moby->fD0, data->f120) ? 2 : 3;
    }
    return 1;
}

static __inline__ f32 facing(Moby *moby, Context *data) {
    if (data->f5C != 0 && moby != data->f5C) {
        return data->fD0;
    }
    return data->f114;
}

static __inline__ f32 same_part(f32 at, f32 from, f32 to) {
    f32 part = at / from;

    return func_00454448(part * to, to);
}

/* Chooses the animation that suits a creature's movement, starts it with the right blend when it is a new one
 * and sets its rate; what the creature is held by or holds follows. Returns the animation's index, or -1. */
s32 moby_motion_update_anim(Moby *moby, Context *motion, Moby *leader)
{
    f32 speed;
    f32 pace;
    f32 turn;
    f32 rate;
    f32 gap;
    f32 heading;
    s32 level;
    s32 best;
    Traits *traits;

    if (motion == 0) {
        return -1;
    }
    speed = length_xy(motion->f120);
    pace = speed;
    if (!(motion->f4 & 0x200)) {
        pace = fmax_asm(speed, motion->fB8);
    }
    if (pace < 0.002f || (motion->f30 == 0 && !(motion->f4 & 0x10000)) || speed < 0.00020000001f) {
        pace = 0.0f;
    }
    turn = motion->fD8;
    if (fabs_asm(turn) < motion->fC0 || motion->f30 == 0) {
        turn = 0.0f;
    }
    level = 0;
    if (!(motion->f4 & 0x1000)) {
        level = 0.0f < pace;
        if (motion->f30 != 0 && motion->fF4 >= 8) {
            level = 2;
        }
    }
    heading = func_00454208(vec_x(motion->f120), vec_y(motion->f120));
    gap = angle_distance(facing(moby, motion), heading);
    best = func_00488A58__pal(moby, motion, level, side_of(moby, motion, level, gap), pace, turn);
    if ((u32)best >= 0xFF) {
        return -1;
    }
    traits = moby->f24->f48[best]->f18->f4;
    if (traits == 0) {
        return -1;
    }
    if (best != moby->f54) {
        Traits *old = moby->f24->f48[moby->f54]->f18->f4;
        f32 frame = 0.0f;
        s32 blend = motion->f34;
        s32 mark = 0;
        Lead *start;

        motion->f4 &= ~0x30;
        if (traits->f8 & 1) {
            frame = func_00472E40(moby->f24->f48[best]->f10);
        }
        if (traits->f8 & 8) {
            blend = 0;
        }
        if (moby->f31 == 0) {
            blend = 0;
        }
        start = moby->f24->f48[best]->f18->f0;
        if (start != 0 && start->f0 != 0) {
            frame = start->f1;
        }
        if (traits->f8 & 0x20) {
            if (motion->f5C == moby) {
                Traits *other = leader->f24->f48[leader->f54]->f18->f4;

                if (other != 0 && (other->f8 & 0x20)) {
                    f32 at = func_0046C940(leader);

                    frame = same_part(at, leader->f24->f48[leader->f54]->f10, moby->f24->f48[best]->f10);
                    if (leader != 0 && leader->f50 != 0) {
                        blend = 1.0f / leader->f50->f1C;
                    }
                }
            } else if (old != 0 && (old->f8 & 0x20)) {
                frame = same_part(moby->f44 + 1.0f, moby->f24->f48[moby->f54]->f10, moby->f24->f48[best]->f10);
            } else if (turn < 0.0f) {
                frame = (moby->f24->f48[best]->f10 >> 1) + (moby->f24->f48[best]->f10 + 1) * 0.125f;
            } else {
                frame = (moby->f24->f48[best]->f10 + 1) * 0.125f;
            }
        }
        if (traits->f5 != 0 && 0.0f < motion->f68) {
            frame = motion->f68;
            motion->f68 = 0.0f;
        }
        if (traits->f6 >= 2 || (traits->f5 != 0 && !(traits->f8 & 4))) {
            mark = 0x10;
        }
        motion->f35 = motion->f35 < blend ? blend : motion->f35;
        func_00474148(moby, best, blend, frame);
        moby->f55 |= mark;
    }
    if (motion->f32 == 0) {
        if (!(traits->f8 & 0x10) && traits->f0 != 0) {
            if (traits->fC != 0.0f) {
                if (speed != 0.0f) {
                    rate = speed / (traits->fC * (moby->f70 / moby->f24->f24));
                } else {
                    rate = fabs_asm(turn) * motion->f110 / (traits->fC * (moby->f70 / moby->f24->f24));
                }
            } else if (traits->f10 != 0.0f) {
                rate = fabs_asm(turn / traits->f10);
            } else {
                rate = motion->f104;
            }
        } else {
            rate = motion->f104;
        }
        rate = rate > 10.0f ? 10.0f : rate;
        rate = rate < 0.0f ? 0.0f : rate;
        moby->f48 = rate;
    }
    if (motion->f5C != 0 && motion->f5C != moby) {
        moby_motion_update_anim(motion->f5C, motion, moby);
    }
    motion->fC = 0;
    return moby->f54;
}
