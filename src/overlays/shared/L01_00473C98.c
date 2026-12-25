/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Player Player;

/* A vector that is always in memory. */
typedef struct { vu0_q v; } Point;

typedef struct {
    u8 pad00[0x3C];
    void (*f3C)(Player *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*f4C)(Player *);
} Methods;

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x24 - 0x14];
    f32 f24;
} Class;

typedef struct Vars Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *f24;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 pad31;
    u16 f32_;
    u16 flags;
    u8 pad36[0x70 - 0x36];
    f32 f70;
    u16 f74;
    u8 pad76[0x98 - 0x76];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    struct Moby *fB8;
    s16 class_id;
    u8 fBE;
    u8 padBF[0xE0 - 0xBF];
    vu0_q fE0;
} Moby;

struct Player {
    u8 pad0000[0x14];
    Methods *methods;
    u8 pad0018[0x39C - 0x18];
    s16 f39C;
    u8 pad039E[0x1848 - 0x39E];
    Moby *f1848;
    u8 pad184C[0x19FC - 0x184C];
    Moby *f19FC;
    u8 pad1A00[0x1A20 - 0x1A00];
    f32 f1A20;
    u8 pad1A24[0x1A80 - 0x1A24];
    vu0_q f1A80;
    u8 pad1A90[0x25CC - 0x1A90];
    s32 f25CC;
    u8 pad25D0[0x266D - 0x25D0];
    u8 f266D;
    u8 pad266E[0x2E20 - 0x266E];
    f32 f2E20;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *f2EF0;
    u8 pad2EF4[0x2EFC - 0x2EF4];
    vu0_q *f2EFC;
};

struct Vars {
    Player *player;
    s32 f4;
    Moby *target;
    s16 fC;
    u8 fE;
    u8 fF;
    f32 f10;
    s32 f14;
    s32 f18;
    Moby *f1C;
};

typedef struct {
    u8 pad00[0x14];
    f32 f14;
} Body;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad08[0x13 - 8];
    u8 f13;
} Record;

extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern Moby *moby_spawn(s32, s32);
extern void moby_delete(Moby *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void moby_set_state(Moby *, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern Record *func_004765F0(Moby *);
extern Record *func_00476660(Moby *);
extern Body *func_00476690(Moby *);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_class_at(s32, s32, Moby *, vu0_q *, s32);
extern Player *func_00510DE0(Moby *);
extern void hero_find_moby_owner(Moby *, Vars *);
extern void func_005165F8(Player *, s32);
extern void func_005168E0(Player *);
extern s32 func_005229E0(Player *, s32, s32, u8 *);
extern s32 func_L00_006231E8(s32);
extern s32 func_L00_006CB920(Player *, s32);
extern void func_L01_00474530(Moby *);
extern s32 func_L01_00474558(Moby *, Moby *);
extern vu0_q moby_cover_sphere_get(Moby *);
extern void func_L01_004749D8(Moby *, Moby *);
extern void target_shell_draw(Moby *);
extern void target_pick_near_point(Moby *, Moby *, vu0_q *, vu0_q *);
extern void func_L01_00539B70(s32, Moby *, s32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

extern s32 D_0021E824;
extern u8 draw_callbacks[4];
extern Player *hero_pointers[];
s32 D_00221980 = 0;

/* v / whole, kept as a division. */
static __inline__ f32 part_of(f32 v, f32 whole) {
    return v / whole;
}

/* How far point is from the player's first position, as a share of 150. */
static __inline__ f32 range_share(Player *player, const vu0_q *point) {
    vu0_q saved[2];

    return part_of(vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_square(vu0_sub_xyz(*player->f2EFC, *point)), vu0_ones()), saved)), 150.0f);
}

/* The square of the distance from b to a on the ground plane. */
static __inline__ f32 distance_squared(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b)));
    return vu0_read_x(sum[0]);
}

/* Keeps a value between two others. */
static __inline__ f32 clamp(f32 v, f32 low, f32 high) {
    v = v > high ? high : v;
    return v < low ? low : v;
}

/* What the player's weapon button does. */
static __inline__ s32 held_button(Player *player) {
    u8 state[0x50];

    return func_005229E0(player, 0, 1, state);
}

/* Whether the player aims with this weapon: alive, in none of four states and not busy. */
#define CAN_AIM(p) ((p)->f2E20 > 0.0f && (p)->f25CC != 0x17 && (p)->f25CC != 0x18 && (p)->f25CC != 0x19 && \
                    (p)->f25CC != 0x1A && (p)->f266D != 0 && func_L00_006231E8((p)->methods->f4C(p)) == 0)

/* Marks a point for the player in a colour. */
static __inline__ void aim_at(Player *player, Moby *moby, s32 color, f32 share, vu0_q *point, s32 kind) {
    if (player->f266D != 0)
        func_L01_00539B70(player->methods->f4C(player), moby, color, share, point, kind, -1, 4, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
}

/* Gives the position of one part of a moby. */
static __inline__ void part_position(Moby *moby, s32 part, vu0_q *out) {
    Moby *owner;

    /* FAKEMATCH: no code. The branches that skip the aim marker have empty delay slots on the disc although `move $a0, $s2` stands at their
     * target. reorg.c takes that move for the slot, because $a0 is dead on the other side; only an asm in front of it ends its search. */
    __asm__("");
    owner = moby;
    /* FAKEMATCH: no code. Behind the asm above the move to $a0 and gcse's copy of &point ($s5) are ready in the same cycle with the same priority
     * in sched2, and the copy goes first by its place. One more insn that waits for $a0 puts the move in front, as on the disc. */
    __asm__("" : "=r"(owner) : "0"(owner));
    moby_joint_world_position(owner, part, out);
}

/* Updates a mount that its player aims: finds the target ahead, marks it for the player and links to it with a beam. */
void func_L01_00473C98(Moby *moby) {
    Vars *vars = moby->vars;
    Player *player;
    vu0_q point;
    vu0_q spot;
    Point dir;

    if (vars->player != 0 && vars->player->f25CC == 1)
        vars->player->methods->f3C(vars->player, 0x1D, 1, 0, 1);
    switch (moby->state) {
    case 0:
        moby->f30 = 0xFF;
        hero_find_moby_owner(moby, vars);
        moby->fBE &= 0xFB;
        moby->flags |= 8;
        vars->fC = -1;
        vars->f10 = 0.0f;
        vars->f14 = -1;
        vars->f18 = -1;
        if (vars->player != 0)
            moby->f74 |= 2;
        else if (vars->f4 != 0)
            moby->f74 |= 1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        player = vars->player;
        if (player != 0) {
            f32 reach;
            f32 charge;
            Moby *target;
            s32 held;

            if (CAN_AIM(player))
                aim_at(player, moby, 0x800FF000, 0.7f, 0, 0x56);
            part_position(moby, 0, &point);
            reach = 8.0f;
            if (D_0021E824 != 1)
                reach = 14.0f;
            dir.v = vu0_resize_copy(vu0_sub_xyz(player->f1A80, point), reach);
            target = 0;
            charge = clamp(part_of(player->f1A20 - 0.45f, 0.55f), 0.0f, 1.0f);
            if (charge != 0.0f) {
                if (player->f19FC != 0 && func_L01_00474558(moby, player->f19FC) && distance_squared(player->f19FC->position, point) < 196.0f) {
                    f32 share;
                    Body *body;

                    target = player->f19FC;
                    share = range_share(vars->player, &target->position);
                    spot = target->position;
                    body = func_00476690(target);
                    if (body != 0)
                        spot = vu0_add_xyz(spot, vu0_scale_xyz(target->fE0, vu0_load_x(body->f14)));
                    if (player->f266D != 0 && player->f2E20 > 0.0f && player->f25CC != 0x17 && player->f25CC != 0x18 && player->f25CC != 0x19 &&
                        player->f25CC != 0x1A && func_L00_006231E8(player->methods->f4C(player)) == 0) {
                        aim_at(player, moby, 0xFF00FFFF, fabs_asm(0.9f - share * 0.65f), &spot, 0x26);
                    }
                    vars->player->f1848 = target;
                }
            }
            target_pick_near_point(moby, target, &point, &dir.v);
            held = held_button(player);
            if (func_L01_00474558(moby, vars->target) && (func_L00_006CB920(player, 0) || held == 8 || held == 4)) {
                if (vars->fE == 0) {
                    func_005165F8(player, -1);
                    vars->fE = 1;
                }
                func_L01_004749D8(moby, vars->target);
            } else {
                if (vars->fE != 0) {
                    func_005168E0(player);
                    vars->fE = 0;
                }
                func_L01_00474530(moby);
            }
        } else if ((moby->fBE & 4) && vars->target != 0) {
            if (func_L01_00474558(moby, vars->target))
                func_L01_004749D8(moby, vars->target);
        } else {
            func_L01_00474530(moby);
        }
        break;
    }
    if (vars->fF != 0) {
        vu0_q place;

        math_approach(&vars->f10, 1.0f, 0.1f);
        callback_list_append(draw_callbacks, target_shell_draw, moby);
        place = moby_cover_sphere_get(vars->target);
        if (vars->f1C == 0 || vars->f1C->state == 0xFE || vars->f1C->state == 0xFD) {
            vars->f1C = moby_spawn(0x2748, 0);
            vars->f1C->fB8 = moby;
            vars->f1C->f30 = 0xFF;
            vars->f1C->f32_ = 0xFF;
            D_00221980 = (s32)vars->f1C;
        }
        if (vars->f1C != 0) {
            vars->f1C->f70 = vars->f1C->f24->f24 * vec_w(place);
            vars->f1C->position = place;
            vars->f1C->state = 10;
            if (vars->target != 0 && vars->target->class_id == 0x268B) {
                if (func_004765F0(vars->target)->f4 & 4)
                    vars->f1C->f98 = vars->f1C->f24->f10;
                else
                    vars->f1C->f98 = 0;
            }
        }
    } else if (vars->f10 > 0.0f) {
        if (vars->target == 0) {
            vars->f10 = 0.0f;
        } else if (vars->target->flags & 1) {
            vars->f10 = 0.0f;
        } else {
            math_approach(&vars->f10, 0.0f, 0.03f);
            if (vars->f10 > 0.0f)
                callback_list_append(draw_callbacks, target_shell_draw, moby);
        }
    }
    if (vars->fF == 0 && vars->f1C != 0) {
        moby_delete(vars->f1C);
        vars->f1C = 0;
        D_00221980 = 0;
    }
    if (vars->f10 != 0.0f && vars->target != 0) {
        if (vars->target->class_id == 0x268B) {
            Record *record = func_00476660(vars->target);

            if (record != 0)
                record->f13 = 2;
        } else {
            Player *other = func_00510DE0(vars->target);

            if (other == 0) {
                s32 i;

                other = hero_pointers[0];
                for (i = 0; i < 10; other = hero_pointers[++i]) {
                    if (other != 0 && other->f2EF0 == vars->target)
                        break;
                }
            }
            if (other != 0)
                other->f39C = 2;
        }
        if (vars->f18 == -1)
            vars->f18 = sound_play_class_at(1, 4, moby, &vars->target->position, 0x260A);
    } else {
        sound_stop_by_index(1, moby);
    }
}
