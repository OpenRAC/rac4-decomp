/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Stat {
    u16 f0;
    u8 pad2[2];
    u32 f4;
    u32 f8;
} Stat;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x31 - 0x21];
    u8 f31;
    u8 pad32[0x67 - 0x32];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    struct Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
    f32 fF0[3];
    u8 padFC[4];
} Moby;

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Hero *);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *f14;
    u8 pad18[0xA0 - 0x18];
    vu0_q fA0;
    u8 padB0[8];
    f32 fB8;
    u8 padBC[0x266D - 0xBC];
    u8 f266D;
    u8 pad266E[0x2EF0 - 0x266E];
    Moby *f2EF0;
};

typedef struct {
    u8 pad0[0x3BA];
    s16 f3BA;
} Player;

typedef struct {
    u8 pad0[0x2B8];
    Hero *hero;
    u8 pad2BC[0x2E0 - 0x2BC];
    u8 airborne;
    u8 pad2E1[7];
    f32 health;
} Vehicle;

typedef struct Vars {
    u8 pad0[0x50];
    f32 health;
    s32 max_health;
    u8 pad58[0x8B - 0x58];
    u8 f8B;
    u8 pad8C[0x170 - 0x8C];
    Vehicle *vehicle;
    u8 pad174[0x180 - 0x174];
    vu0_q seat_position;
    vu0_q f190;
    f32 f1A0[4];
    u8 pad1B0[0x1CD - 0x1B0];
    u8 f1CD;
    u8 f1CE;
    u8 f1CF;
    u8 pad1D0[4];
    f32 f1D4;
    u8 pad1D8[0x1F8 - 0x1D8];
    f32 mount_progress;
    u8 pad1FC[6];
    u8 hit_hazard;
    u8 f203;
    s16 f204;
    s16 f206;
    s16 f208;
    u8 pad20A[6];
    u8 f210;
    u8 pad211[3];
    f32 f214;
} Vars;

extern f32 func_00454328(f32, f32);
extern f32 func_00454370(f32, f32);
extern void func_0045CD90(s32, s32, void *);
extern void func_0045E168(s32, s32, s32);
extern const char *func_0045E850(s32);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern void func_0046C6B0(void *);
extern f32 func_0046C940(Moby *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void sound_stop_handle(s16);
extern s32 func_004E2EF0(s32, s32, void *);
extern s32 func_L00_005A1078(void);
extern void func_L01_005DBEC8(s32, const char *, s32);
extern s32 func_L01_005DC178(s32);
extern void func_L01_00522BE0(s32, vu0_q);
extern void func_L01_00522C48(s32, f32 *);
extern s32 func_L01_00598028(void *, f32, f32, f32);
extern s32 func_L01_006B8CC0(Moby *, s32, s32);
extern void func_L04_004C72A0(void);
extern s32 hoverbike_setup(Moby *, Vars *);
extern void func_L02_004C67C8(Moby *);
extern void func_L02_004C6950(Moby *, Vars *);
extern void func_L02_004CA658(Moby *, Vars *);
extern void func_L02_004CCEC8(Moby *);
extern void func_L02_004CD3B0(Moby *);
extern u8 D_00171DBD[];
extern Stat message_records[];
extern u32 D_0021DAF0;
extern s32 D_0021DE3C;
extern s32 current_level;
extern s32 D_0021EE54;
extern s32 D_0021F224;
extern vu0_q D_L02_00222150[];
extern vu0_q D_L02_00222170[];
extern vu0_q D_L02_00222190[];
extern vu0_q D_L02_002221B0[];
extern s32 D_00222B9C;
extern Player *D_003367B8[];

/* Seat points and turns of the two players, and the tilt of the view. */
vu0_q *D_L02_00222160[1] = { D_L02_00222150 };
vu0_q *D_L02_00222180[1] = { D_L02_00222170 };
vu0_q *D_L02_002221A0[1] = { D_L02_00222190 };
f32 D_L02_002221A4 = -1.5707964f;
f32 D_L02_002221A8 = 1.5707964f;
vu0_q *D_L02_002221C0[1] = { D_L02_002221B0 };
f32 D_L02_002221C4[1] = { 0.0f };

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->fC0[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->fC0[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->fC0[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* Counts an event. */
static __inline__ void stat_count(Stat *stat) {
    if (stat->f0 < 0xFFFF) {
        stat->f0++;
    }
}

/* Keeps the latest time of an event. */
static __inline__ void stat_time(Stat *stat, u32 time) {
    if (stat->f4 < time) {
        stat->f4 = time;
    }
}

/* Counts an event and marks its time and the planet. */
static __inline__ void stat_mark(Stat *stat) {
    stat_count(stat);
    stat_time(stat, D_0021DAF0);
    stat->f8 = stat->f8 | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

/* Update of a hoverbike: sets it up, places the seats, brings the rider onto the seat, warns of
   low health, records the first ride and queues its shadow, drawing and sounds. */
void hoverbike_update(Moby *moby) {
    Vars *vars = moby->fAC;
    s32 update_sounds = 1;
    f32 value;
    Vehicle *vehicle;

    if (moby->f20 == 0) {
        if (!hoverbike_setup(moby, vars)) {
            return;
        }
        update_sounds = 0;
    }
    if (moby->f20 == 1) {
        if (!func_L01_006B8CC0(moby, vars->f210 == 0xFF, vars->f210 == 2)) {
            return;
        }
        func_L02_004C6950(moby, vars);
        if (D_0021F224) {
            func_L02_004CCEC8(moby);
        } else {
            Hero *hero = vars->vehicle->hero;
            vu0_q offset;
            f32 turn;

            if (hero->f14->f4C(hero) == 0) {
                offset = vu0_turn(*D_L02_00222180[0], moby->fC0);
                turn = D_L02_002221A4;
            } else {
                offset = vu0_turn(*D_L02_002221A0[0], moby->fC0);
                turn = D_L02_002221A8;
            }
            vars->seat_position = vu0_add_xyz(moby->f10, offset);
            vars->f214 = func_00454328(moby->fF0[2], turn);
            offset = vu0_scale_xyz(offset, vu0_const_x(0x3F000000));
            vars->f190 = vu0_add_xyz(offset, vu0_turn(*D_L02_002221C0[0], moby->fC0));
            vars->f1A0[0] = 0.0f;
            vars->f1A0[1] = 0.2617994f;
            vars->f1A0[2] = func_00454328(moby->fF0[2], turn * D_L02_002221C4[0]);
            func_L01_00522BE0(vars->f1CD, vu0_add_xyz(vars->f190, moby->f10));
            func_L01_00522C48(vars->f1CD, vars->f1A0);
        }
    }
    if (vars->f8B == 1) {
        if (D_0021EE54 == 1) {
            moby->f67 = 8;
            vars->f8B = 0;
        } else {
            func_0046C6B0(moby);
        }
        return;
    }
    vehicle = vars->vehicle;
    if (vehicle != NULL) {
        Hero *hero;

        value = vehicle->health;
        vars->health = value;
        hero = vehicle->hero;
        if (hero != NULL && value < (f32)(vars->max_health / 2)) {
            if (D_0021EE54 != 1) {
                func_0045E168(0x2FA0, 0x675, 2);
            } else if (D_00171DBD[0] && value > 0.0f && hero->f266D &&
                       (func_L01_005DC178(hero->f14->f4C(hero)) & 0x20) && message_records[2015].f0 == 0) {
                func_L01_005DBEC8(hero->f14->f4C(hero), func_0045E850(0x339B), 150);
                stat_count(&message_records[2015]);
            }
        }
    }
    if (moby->f67 == 10) {
        if (vars->f1CF == 0) {
            func_004E2EF0(7, 0, moby);
            sound_stop_handle(vars->f208);
            sound_stop_handle(vars->f206);
            sound_stop_handle(vars->f204);
            vars->f1CF = 1;
        }
        return;
    }
    if (D_0021EE54 != 1 && !func_L00_005A1078() && D_0021DE3C != 2 && moby->f20 == 4 && vars->vehicle != NULL &&
        vars->vehicle->hero != NULL && message_records[1782].f0 == 0) {
        if (message_records[1782].f4 == 0) {
            if (message_records[1782].f4 < D_0021DAF0) {
                message_records[1782].f4 = D_0021DAF0;
            }
        } else if (D_0021DAF0 - message_records[1782].f4 > 50) {
            s32 i;
            Player *player;

            if (message_records[1782].f4 < D_0021DAF0) {
                message_records[1782].f4 = D_0021DAF0;
            }
            func_0045CD90(0x326E, 6, func_L04_004C72A0);
            stat_mark(&message_records[1782]);
            for (i = 0, player = D_003367B8[0]; i < 10; player = D_003367B8[++i]) {
                if (player != NULL) {
                    player->f3BA = 25;
                }
            }
        }
    }
    if (vehicle->hero != NULL) {
        if (moby->f20 == 3) {
            if (func_0046C940(vehicle->hero->f2EF0) > 7.0f) {
                f32 part = vars->mount_progress;
                f32 height;
                Hero *hero;

                if (part < 0.5f) {
                    height = 1.0f - part * 2.0f;
                } else {
                    height = (part - 0.5f) * 2.0f;
                }
                value = 1.0f - height * height;
                hero = vehicle->hero;
                hero->fA0 = vector_lerp(
                    vars->seat_position,
                    vu0_add_z(vu0_turn_point(*D_L02_00222160[0], moby->fC0, moby->f10), vu0_float_x(value * 2.5f)),
                    vars->mount_progress);
                vehicle->hero->f2EF0->f10 = vehicle->hero->fA0;
                vehicle->hero->fB8 = func_00454328(moby->fF0[2], func_00454370(vars->f214, moby->fF0[2]) * (1.0f - vars->mount_progress));
                vehicle->hero->f2EF0->fF0[2] = vehicle->hero->fB8;
                euler_basis(vehicle->hero->f2EF0, vehicle->hero->f2EF0->fF0);
            } else {
                vehicle->hero->fA0 = vars->seat_position;
                vehicle->hero->f2EF0->f10 = vehicle->hero->fA0;
                vehicle->hero->fB8 = vars->f214;
                vehicle->hero->f2EF0->fF0[2] = vehicle->hero->fB8;
                euler_basis(vehicle->hero->f2EF0, vehicle->hero->f2EF0->fF0);
            }
        } else {
            func_L02_004C67C8(moby);
        }
    }
    if (vehicle->health <= 0.0f) {
        return;
    }
    if (vars->hit_hazard == 0) {
        if (vehicle->airborne) {
            func_L01_00598028(moby, 24.0f, -1.0f, 1.5f);
        } else {
            vu0_q from = vu0_add_xyz(moby->f10, vu0_scale_xyz(moby->fC0[2], vu0_const_x(0x3E800000)));
            vu0_q to = vu0_sub_xyz(from, vu0_scale_xyz(moby->fC0[2], vu0_const_x(0x40000000)));

            func_L01_00598028(moby, 24.0f, vec_z(vector_lerp(from, to, vars->f1D4)), 1.5f);
        }
    }
    if ((u32)(moby->f20 - 3) < 2 && moby->f31 && vehicle->health > 0.0f) {
        func_00449A28(&D_00222B9C, func_L02_004CD3B0, moby);
    }
    if (update_sounds) {
        func_L02_004CA658(moby, vars);
    }
}
