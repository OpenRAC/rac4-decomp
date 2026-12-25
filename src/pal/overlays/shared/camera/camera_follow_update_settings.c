/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x20];
    s8 f20;
} Moby;

typedef struct {
    u8 pad00[0x5F0];
    Moby *f5F0;
} Rider;

typedef struct {
    u8 pad00[0x3A];
    u8 f3A;
} Damage;

typedef struct {
    u8 pad00[0x100];
    f32 f100;
    f32 f104;
    u8 pad108[0x98];
    s32 f1A0;
} Pad;

typedef struct {
    u8 pad00[0x40];
    vu0_q f40;
    u8 pad50[0xA0];
    u8 *fF0;
    u8 padF4[0x8];
    s32 fFC;
    s32 f100;
    s32 f104;
    u8 pad108[0x14];
    s32 f11C;
    u8 pad120[0x6];
    s16 f126;
    u8 pad128[0x3];
    u8 f12B;
    u8 f12C;
    u8 pad12D[0x6];
    u8 f133;
    Pad *f134;
    u8 pad138[0xC];
    s32 f144;
    f32 f148;
    u8 pad14C[0x174];
} Hero;

typedef struct {
    u8 *f0;
    s32 f4;
} Target;

typedef struct {
    u8 pad00[0x108];
    f32 f108[6];
    u8 pad120[0x24];
    Target f144;
    u8 pad14C[0x4];
    Hero f150;
    void (*f410)(s32);
    u8 pad414[0x5C];
} Player;

typedef struct {
    u8 pad00[0xD0];
    f32 fD0;
    u8 padD4[0x30];
    f32 f104;
    u8 pad108[0x8];
    f32 f110;
    s32 f114;
} LookPoint;

typedef struct {
    u8 pad00[0x4E];
    s16 f4E;
} Sweep;

typedef struct {
    s32 f0;
    u8 pad04[0xC];
    s32 f10;
} Approach;

typedef struct {
    u8 pad00[0x12];
    s16 f12;
    s16 f14;
    s16 f16;
    u8 pad18[0x118];
    f32 f130;
    u8 pad134[0x118];
    f32 f24C;
} Follow;

typedef struct {
    u8 pad00[0x70];
    Follow *f70;
    u8 pad74[0x20];
    s32 f94;
} Camera;

typedef struct {
    s32 f0;
} Int;

typedef struct {
    f32 f0;
} Float;

extern Player D_00230380[];
extern s32 D_L00_002221D8[2];
extern f32 camera_arm_blend[2];
extern s32 D_0021EEA8;
extern Moby *D_L01_00247900[];
Float D_L00_00222070 = { 0.0125f };
Int D_L00_0022208C = { 0 };
Float D_L00_00222090 = { 1.0f };
Float D_L00_00222094 = { 3.0f };
Float D_L00_00222098 = { 2.0f };

s32 func_L00_0059BA80(s32);
s32 func_00453CE8(s32 *);
s32 timer_tick_short(s16 *);
f32 func_00454328(f32, f32);
f32 angle_distance(f32, f32);
void func_L00_0058EB68(s32, f32, f32);
void func_L00_0058EB10(s32, f32, f32);
void func_L00_0058EC00(s32);
void func_L00_0058EBC8(s32);
void func_L00_0058EAD8(s32, s32);
void func_L00_0058EC40(s32, s32);
void func_L00_0058EC78(s32, f32, f32, f32);
void func_L00_0058E9E8(s32, f32, f32);
void func_L00_0058E990(s32, s32, f32, f32);
void func_L00_0058EFF0(s32, vu0_q *, f32, f32);
void func_L00_0058F050(s32, vu0_q *, f32, f32);
Rider *func_L00_006AC998(void);
s32 coll_test_sphere(vu0_q *, s32, void *, s32, f32);
Damage *func_00476F70(Moby *);

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* The direction of an angle on the ground, w kept. */
static __inline__ void flat_direction(vu0_q *direction, f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *direction = vu0_set_xyz(*direction, vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
}

static __inline__ u8 state_of(u8 *moby) {
    return moby[0x20];
}

/* Adjusts the height, distance, springs and steering of the follow camera each frame to what the player does, and notes
 * whether something that can be damaged is within 15 units. facing is read before it is set, as on the disc: only its w is
 * left. */
void camera_follow_update_settings(Camera *camera) {
    vu0_q facing;
    s32 keep = 0;
    s32 player = camera->f94;
    Player *entry = &D_00230380[player];
    Hero *hero = &entry->f150;
    LookPoint *point = (LookPoint *)((u8 *)camera->f70 + 0x60);
    Sweep *sweep = (Sweep *)((u8 *)camera->f70 + 0x210);
    Approach *approach = (Approach *)((u8 *)camera->f70 + 0x260);
    s32 volume;
    vu0_q *center;
    Rider *rider;
    s32 count, k;

    volume = func_L00_0059BA80(player);
    if (hero->f100 == 0x7E || hero->f100 == 0x7A || hero->f100 == 0x99 || hero->f100 == 0x7B) {
        sweep->f4E = 1;
    }
    if (hero->f11C == 0 || point->f114 != 0) {
        f32 speed = point->f110;
        f32 rise;

        if (speed > 2.0f) {
            speed = 2.0f;
        }
        rise = speed * 0.5f;
        point->f104 = (D_L00_00222070.f0 - 0.002f) * rise + 0.002f;
        if (hero->f11C != 0) {
            func_00453CE8(&point->f114);
        } else {
            point->f114 = 12;
        }
    }
    if (hero->f104 == 0x1E) {
        camera->f70->f130 = 0.75f;
        func_L00_0058EB68(player, 0.04f, 0.2f);
    }
    if (hero->fFC == 0xD && hero->f144 != 0) {
        flat_direction(&facing, func_00454328(hero->f148, 3.1415927f));
        func_L00_0058EFF0(player, &facing, 0.20943952f, 0.0f);
        func_L00_0058EC00(player);
    }
    if (hero->f104 == 0x11) {
        point->fD0 = 0.25f;
        func_L00_0058E9E8(player, 0.5f, 0.003f);
        D_L00_002221D8[player] = 0x10A4;
    } else {
        func_L00_0058EC40(player, 0x1004);
        D_L00_002221D8[player] = 0x1084;
    }
    if (hero->f104 == 5 && D_0021EEA8 == 0) {
        LookPoint *look = (LookPoint *)((u8 *)camera->f70 + 0x60);

        keep = 1;
        if (hero->f12B == 1 && volume == -1) {
            look->fD0 = 0.25f;
            func_L00_0058E9E8(player, 1.5f, 0.003f);
        } else {
            look->fD0 = 0.25f;
            func_L00_0058E9E8(player, 2.5f, 0.003f);
        }
    }
    if (hero->f104 == 0x10) {
        point->fD0 = 0.25f;
    }
    if (hero->f12C != 0 && hero->f133 != 0 && approach->f0 == 0 && volume == -1) {
        f32 gain = 0.003f;

        func_L00_0058E990(player, 1, 6.75f, gain);
        if (keep == 0) {
            point->fD0 = 2.0f;
            func_L00_0058E9E8(player, 2.75f, gain);
        }
    }
    if (hero->f12B == 1) {
        if (approach->f0 == 0 && volume == -1) {
            f32 gain = 0.003f;

            func_L00_0058E990(player, 1, D_L00_00222094.f0, gain);
            if (keep == 0) {
                point->fD0 = D_L00_00222090.f0;
                func_L00_0058E9E8(player, D_L00_00222098.f0, gain);
            }
        }
        camera->f70->f24C = 0.6f;
    }
    if (entry->f410 != 0) {
        entry->f410(player);
    }
    {
        Player *other = &D_00230380[player];

        if (other->f144.f0 != 0 && approach->f10 < 2) {
            if (state_of(other->f144.f0) == 0xFE || state_of(other->f144.f0) == 0xFD) {
                other->f144.f0 = 0;
            } else {
                Player *turn;

                if (fabs_asm(hero->f134->f100) >= 0.3f || fabs_asm(hero->f134->f104) >= 0.3f) {
                    other->f144.f4 = 533;
                }
                turn = &D_00230380[player];
                if (turn->f144.f4 >= 334) {
                    func_00453CE8(&D_00230380[player].f144.f4);
                    if (turn->f144.f4 < 334) {
                        turn->f144.f4 = 0;
                    }
                } else {
                    s32 time = turn->f144.f4 + 1;

                    turn->f144.f4 = time < 334 ? time : 333;
                    func_L00_0058F050(player, (vu0_q *)(turn->f144.f0 + 0x10), ratio(turn->f144.f4, 333.0f) * 1.5707964f, 0.0f);
                    func_L00_0058EC00(player);
                    func_L00_0058EB10(player, 0.03f, 0.2f);
                }
            }
        }
    }
    rider = func_L00_006AC998();
    if (rider != 0 && rider->f5F0 != 0 && rider->f5F0->f20 >= 0) {
        Player *turn = &D_00230380[player];
        s32 time = turn->f144.f4 + 1;

        turn->f144.f4 = time < 334 ? time : 333;
        func_L00_0058F050(player, (vu0_q *)((u8 *)rider->f5F0 + 0x10), ratio(turn->f144.f4, 333.0f) * 1.5707964f, 0.0f);
        func_L00_0058EC00(player);
        func_L00_0058EB10(player, 0.03f, 0.2f);
    }
    if (D_00230380[player].f144.f0 == 0 && rider != 0 && rider->f5F0 == 0) {
        D_00230380[player].f144.f4 = 0;
    }
    if (hero->f100 == 0x83) {
        func_L00_0058EC00(player);
        func_L00_0058EB10(player, 1.0f, 1.0f);
        func_L00_0058EB68(player, 0.06f, 0.2f);
        func_L00_0058EBC8(player);
    }
    if (hero->f100 == 0x7D) {
        func_L00_0058EB10(player, 0.04f, 0.2f);
        func_L00_0058EFF0(player, (vu0_q *)(hero->fF0 + 0xC0), 0.7853982f, 0.017453292f);
        func_L00_0058E990(player, 0, 3.0f, 0.003f);
        func_L00_0058EC78(player, -1.0f, -1.0f, 0.18f);
        func_L00_0058EBC8(player);
    }
    if (approach->f10 < 2 && hero->f100 != 0x83 && hero->f100 != 0x7D
        && (hero->f100 == 0x80 || hero->f100 == 0x84 || hero->f126 != 0) && (hero->f134->f1A0 & 3) != 0) {
        Follow *follow;

        func_L00_0058EAD8(player, 0);
        center = &hero->f40;
        func_L00_0058EC00(player);
        func_L00_0058EB10(player, 0.04f, 0.2f);
        follow = camera->f70;
        follow->f16 = 0;
        follow->f12 = 0;
        follow->f14 = 0;
    } else if (hero->f104 == 0x25) {
        Follow *follow;

        func_L00_0058EAD8(player, 0);
        center = &hero->f40;
        func_L00_0058EC00(player);
        func_L00_0058EB10(player, 0.005f, 0.025f);
        follow = camera->f70;
        follow->f16 = 0;
        follow->f12 = 0;
        follow->f14 = 0;
    } else {
        center = &hero->f40;
        if (D_L00_0022208C.f0 != 0) {
            Follow *follow = camera->f70;
            f32 turns[4];
            f32 sum = 0.0f;
            f32 calm;
            s32 i;

            for (i = 0; i < 4; i++) {
                turns[i] = angle_distance(entry->f108[i + 1], entry->f108[i + 2]);
                sum += turns[i];
            }
            sum *= 0.25f;
            calm = sum * 5.0f;
            calm = calm < 1.0f ? calm : 1.0f;
            calm = 1.0f - calm;
            if (calm < 0.3f) {
                follow->f12 = 27;
            }
            if (follow->f12 != 0) {
                if (timer_tick_short(&follow->f12)) {
                    follow->f14 = 37;
                }
                func_L00_0058EC00(player);
                {
                    s32 time = (u16)follow->f16 + 1;

                    follow->f16 = time;
                    follow->f16 = (s16)time < 26 ? time : 25;
                }
                func_L00_0058EB10(player, ratio(follow->f16, 25.0f) * (0.04f - 0.015f) + 0.015f, 0.2f);
                camera_arm_blend[player] = 0.0f;
            } else if (follow->f14 != 0) {
                f32 total;

                timer_tick_short(&follow->f14);
                total = 37.0f;
                camera_arm_blend[player] = follow->f14 / total * -0.85f + 0.85f;
                follow->f16 = 0;
            } else {
                follow->f16 = 0;
                camera_arm_blend[player] = 0.85f;
            }
        }
    }
    approach->f10 = 0;
    count = coll_test_sphere(center, 1, hero->fF0, 0, 15.0f);
    if (count > 0) {
        for (k = 0; k < count; k++) {
            Damage *damage = func_00476F70(D_L01_00247900[k]);

            if (damage != 0 && (f32)damage->f3A != 0.0f) {
                approach->f10 = 1;
                break;
            }
        }
    }
}
