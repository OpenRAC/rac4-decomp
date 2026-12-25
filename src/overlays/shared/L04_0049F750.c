/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct Rider Rider;

typedef struct {
    u8 pad00[0x4C];
    s32 (*f4C)(Rider *);
} RiderTable;

struct Rider {
    u8 pad0000[0x14];
    RiderTable *table;
    u8 pad0018[0x266D - 0x18];
    u8 f266D;
    u8 pad266E[0x2F10 - 0x266E];
    s32 index;
};

typedef struct {
    u8 pad000[0x2B8];
    Rider *driver;
    Rider *gunner;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 f2D8;
    u8 pad2DC[0x2E8 - 0x2DC];
    f32 health;
} Ride;

typedef struct {
    u8 pad000[0x50];
    f32 health;
    s32 full_health;
    u8 pad058[0x8B - 0x58];
    u8 f8B;
    u8 pad08C[0x2D0 - 0x8C];
    Ride *ride;
    u8 pad2D4[0x2E0 - 0x2D4];
    s32 f2E0;
    u8 pad2E4[0x317 - 0x2E4];
    u8 f317;
    u8 pad318[0x32C - 0x318];
    u8 f32C;
    u8 pad32D;
    s8 f32E;
    u8 f32F;
    s16 f330;
    s16 target;
    u8 f334;
    u8 pad335[0x630 - 0x335];
    vu0_q yaw;
    u8 pad640[0x30];
    vu0_q pitch;
    u8 pad680[0x725 - 0x680];
    u8 f725;
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x64 - 0x21];
    u8 f64;
    u8 pad65[0xAC - 0x65];
    Vars *vars;
    u8 padB0[0xF0 - 0xB0];
    f32 angles[3];
} Moby;

typedef struct {
    u16 count;
    u16 pad2;
    u32 time;
    u32 mask;
} Stat;

typedef struct {
    u8 pad00[5];
    u8 f05;
    u8 pad06[0xA8 - 6];
    u8 fA8[4];
} Options;

extern Options D_00171D38;
extern Stat message_records[];
extern u32 D_0021DA70;
extern s32 *hero_count_ptr;
extern s32 game_state;
extern s32 current_level;
extern s32 D_0021E694, D_0021E698;
extern s32 D_0021EA58;
extern s32 D_0021EF20;
extern u8 *D_00222714;
extern u8 *D_00362BF8[];

extern s32 func_L04_0049F448(Moby *, Vars *);
extern s32 func_L01_006B36F8(Moby *, s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern void func_L04_00498038(Moby *, Vars *);
extern void moby_delete(Moby *);
extern s32 message_request_once(s32, s32, s32);
extern s32 func_L00_0061E770(s32);
extern s32 text_get(s32);
extern void func_L00_0061E4C8(s32, s32, s32);
extern void func_L04_00497B08(Moby *, Vars *);
extern void func_L00_005F1778(void *, vu0_q *, s32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern f32 math_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern vu0_q func_004FE2B0(vu0_q, vu0_q, f32);
extern s32 func_00453568(u8 *);
extern void func_004209C0(s32, s32);
extern void func_L04_0049A540(Moby *);
extern s32 func_L01_00593D50(Moby *, f32, f32, f32);
extern void func_L04_0049E928(Moby *);
extern s32 func_L00_005A00F8(void);
extern void func_0045C598(s32, s32, void *);
extern void func_L04_0049F710(void);
extern void func_L04_00522928(s32, s32, s32);
extern s32 timer_tick_short(s16 *);

/* The length of v's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Turns a joint a part of the way from its old turn to an angle about one axis. */
static __inline__ vu0_q turn_from(s32 axis, f32 angle, vu0_q from, f32 rate) {
    return func_004FE2B0(vu0_axis_quat_of(axis, angle), from, rate);
}

/* Notes the time of an event. */
static __inline__ void touch(Stat *stat) {
    if (D_0021DA70 > stat->time) {
        stat->time = D_0021DA70;
    }
}

#define TOUCH(s) if ((s).time < D_0021DA70) (s).time = D_0021DA70

/* Counts an event and notes its time and level. */
static __inline__ void count_event(s32 id) {
    Stat *stat = &message_records[id];

    if (stat->count < 0xFFFF) {
        stat->count++;
    }
    touch(stat);
    stat->mask = stat->mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

/* Runs a vehicle with a gun turret for one frame: its warnings to the driver, the turret, which follows a target or goes
   back to its place, and the hints about the vehicle. */
void func_L04_0049F750(Moby *moby) {
    Vars *vars = moby->vars;
    Ride *ride;
    Rider *rider;

    if (moby->state == 0) {
        func_L04_0049F448(moby, vars);
        return;
    }
    if (moby->state == 2) {
        if (func_L01_006B36F8(moby, vars->f334 == 0xFF, 0) == 0) {
            return;
        }
        moby_set_state(moby, 1, -1);
    }
    if (vars->f8B == 1) {
        func_L04_00498038(moby, vars);
        moby_delete(moby);
        return;
    }
    ride = vars->ride;
    if (ride != 0) {
        vars->health = ride->health;
        rider = ride->driver;
        if (rider != 0 && vars->health < (f32)(vars->full_health / 2)) {
            if (D_0021E694 != 1) {
                message_request_once(0x2FA0, 0x675, 2);
            } else if (D_00171D38.f05 != 0 && vars->health > 0.0f && rider->f266D != 0 &&
                       (func_L00_0061E770(rider->table->f4C(rider)) & 0x20)) {
                if (message_records[2015].count == 0) {
                    func_L00_0061E4C8(rider->table->f4C(rider), text_get(0x339B), 0xB4);
                    if (message_records[2015].count < 0xFFFF) {
                        message_records[2015].count++;
                    }
                }
            }
        }
    }
    if (*hero_count_ptr >= 2) {
        moby->f64 = 0x10;
    }
    if (ride->f2D8 & 8) {
        vars->f2E0 = 0;
    }
    if (moby->state == 1) {
        if (D_0021E694 == 0 && D_0021E698 == 0 && vars->target >= 0) {
            if (ride->driver == 0) {
                vars->target = -1;
                func_L04_00497B08(moby, vars);
            } else {
                vu0_q target, origin;
                vu0_q way;
                f32 angle;

                func_L00_005F1778(D_00222714 + (vars->target << 8), &target, 0);
                moby_joint_world_position(moby, 9, &origin);
                way = vu0_sub_xyz(target, origin);
                angle = angle_sub(math_atan2(vec_x(way), vec_y(way)), moby->angles[2]);
                vars->yaw = turn_from(2, angle, vars->yaw, 0.8f);
                angle = angle_sub(-math_atan2(length_xy(way), vec_z(way)), moby->angles[1]);
                angle = angle < 0.2617994f ? angle : 0.2617994f;
                angle = angle > -0.7853982f ? angle : -0.7853982f;
                vars->pitch = func_004FE2B0(vu0_axis_quat_of(1, angle), vars->pitch, 0.8f);
            }
        }
        if (vars->f725 != 0 && func_00453568(&vars->f725) != 0) {
            func_L04_00497B08(moby, vars);
        }
        if (ride->gunner == 0 && vars->f32C != 0x40) {
            if (vars->f32C != 0x7F) {
                func_004209C0(vars->f32C, 0);
            }
            vars->f32C = 0x40;
            func_L04_00497B08(moby, vars);
        }
        if (vars->f32E >= 0) {
            vu0_q turn;

            turn = vu0_axis_quat_of(2, 0.0f);
            vars->f32E--;
            if (vars->f32E != 0) {
                vars->yaw = func_004FE2B0(turn, vars->yaw, 0.9f);
                vars->pitch = func_004FE2B0(turn, vars->pitch, 0.9f);
            } else {
                vars->yaw = turn;
                vars->pitch = turn;
            }
        }
        if (ride->gunner != 0 && vars->f317 != 0 && (ride->f2D8 & 8)) {
            func_L04_0049A540(moby);
        }
    }
    func_L01_00593D50(moby, 24.0f, -1.0f, 0.0f);
    func_L04_0049E928(moby);
    if (func_L00_005A00F8() == 0 && game_state != 2 && D_0021E694 != 1 && vars->ride != 0 && vars->ride->driver != 0) {
        if (message_records[652].count == 0) {
            if (message_records[652].time == 0) {
                TOUCH(message_records[652]);
            } else if (D_0021DA70 - message_records[652].time >= 0x1F) {
                s32 i;
                u8 *player;

                TOUCH(message_records[652]);
                if (D_00171D38.fA8[vars->ride->driver->index] == 0) {
                    D_0021EF20 = 1;
                    if (D_0021E694 == 0 && D_0021E698 == 1) {
                        func_0045C598(0x34B4, 2, func_L04_0049F710);
                    } else {
                        func_0045C598(0x34B3, 2, func_L04_0049F710);
                    }
                } else {
                    D_0021EF20 = 1;
                    if (D_0021E694 == 0 && D_0021E698 == 1) {
                        func_0045C598(0x3270, 2, func_L04_0049F710);
                    } else {
                        func_0045C598(0x326F, 2, func_L04_0049F710);
                    }
                }
                count_event(652);
                for (i = 0, player = D_00362BF8[0]; i < 10; player = D_00362BF8[++i]) {
                    if (player != 0) {
                        *(s16 *)(player + 0x3BA) = 0x1E;
                    }
                }
            }
        }
    }
    if (D_0021E694 == 0 && D_0021E698 == 0 && current_level == 0xD && D_0021EA58 == 1 && ride->driver != 0) {
        if (vars->f32F < 60) {
            vars->f32F++;
            if (vars->f32F == 60) {
                func_L04_00522928(0x2877, 0x1F5, 2);
            }
        }
        timer_tick_short(&vars->f330);
    }
}
