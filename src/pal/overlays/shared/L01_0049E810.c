/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct Order {
    s32 kind;
    Moby *target;
} Order;

typedef struct Motion {
    f32 f0;
    s32 f4;
    u8 pad8[0x10];
    Moby *source;
    u8 pad1C[0xE];
    s16 f2A;
} Motion;

typedef struct Vars {
    u8 pad0[0x50];
    f32 health;
    s32 max_health;
    u8 pad58[0x40];
    s32 f98;
    u8 pad9C[0x44];
    s32 fE0;
    u8 padE4[0x14];
    s32 fF8;
    u8 padFC[4];
    s16 f100;
    u8 pad102[0x1E];
    void *f120;
    s32 f124;
    u8 pad128[0x48];
    f32 f170;
    u8 pad174[0x54];
    s32 f1C8;
    u8 pad1CC[0xD7];
    u8 f2A3;
    u8 pad2A4[0x7C];
    s32 f320;
    u8 pad324[0xA];
    s16 f32E;
    u8 pad330[0x88];
    s16 f3B8;
    u8 pad3BA[0x2B6];
    u8 f670;
    u8 pad671;
    u8 slot;
    u8 pad673[2];
    u8 run;
    u8 pad676[3];
    u8 f679;
    u8 pad67A[8];
    u8 f682;
    u8 f683;
    u8 f684;
    u8 pad685[4];
    u8 f689;
    u8 pad68A[0x1C];
    s16 f6A6;
    u8 pad6A8[4];
    s16 f6AC;
    u8 pad6AE[0xE];
    Order *order;
    u8 pad6C0[4];
    Moby *f6C4;
    Moby *shadow;
    u8 pad6CC[8];
    s32 line;
    u8 pad6D8[4];
    s32 f6DC;
    u8 pad6E0[0x10];
    vu0_q f6F0;
    u8 pad700[0x10];
    vu0_q place;
    u8 pad720[0x10];
    s32 f730;
    u8 pad734[8];
    s32 f73C;
    u8 pad740[0x18];
    f32 f758;
    u8 pad75C[4];
    f32 f760;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x2A];
    s32 color;
    u8 pad64[3];
    u8 f67;
    u8 f68;
    u8 f69;
    u8 pad6A[0x42];
    Vars *vars;
    u8 padB0[8];
    Moby *owner;
    s16 class_id;
    u8 fBE;
    u8 padBF;
    vu0_q axes[3];
};

typedef struct Player {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x23C];
    Moby *f2EC;
    u8 pad2F0[0x22DC];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
} Player;

typedef struct Squad {
    u8 pad0;
    u8 f1;
    u8 pad2[0x1A];
    s32 f1C;
    u8 pad20[8];
    s32 f28;
    u8 pad2C[0xD4];
    u8 f100[0xD0];
    Moby *members[4];
    s32 f1E0[4];
    s32 f1F0;
} Squad;

typedef struct Line {
    u8 pad0[0xC];
    u16 id;
    u8 padE[2];
} Line;

extern s32 game_frame_count;
extern s32 D_0021DE3C;
extern s32 current_level;
extern s32 D_0021F218;
extern Player *current_hero;
extern u8 D_002215D0;
extern Line *D_00221484;
extern u8 D_00221318;
f32 D_L01_00221D90 = -1.0f;
extern f32 D_L01_00221D94;
extern f32 D_L01_00221D98;
extern s32 D_L01_0024AE3C[];

extern Squad *func_0047DE20(void);
extern s32 func_L01_004A38C8(Moby *);
extern void squad_update(void);
extern s32 func_L00_005A1078(void);
extern s32 func_00481888(Moby *);
extern void func_L01_004A3EB0(Moby *);
extern s32 func_004892E0(Moby *);
extern s32 moby_handle_hit(Moby *);
extern s32 func_004E2EF0(s32, u32, void *);
extern void func_L01_004A97E0(Moby *, f32);
extern f32 func_00472EB8(f32, f32);
extern void func_L01_004A6488(Moby *, f32);
extern void func_L01_005A7B30(Moby *, s32, s32, s32, s32);
extern s32 func_0047DBE0(s32);
extern void sound_stop_by_index(s32, Moby *);
extern s32 func_00483D08(Moby *);
extern s32 func_L01_00598028(Moby *, f32, f32, f32);
extern void moby_update_tint(Moby *, s32);
extern void func_L01_005AC970(Moby *, s32, s32);
extern void func_L01_004A6770(Moby *);
extern s32 func_0047DDE8(s32);
extern void func_L01_004A4A40(Moby *, s32);
extern s32 func_0047DD58(s32);
extern void func_L01_004A4B00(Moby *, s32);
extern void func_00489328(Moby *, f32, f32, f32, f32);
extern void func_00489398(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_004A92C8(Moby *);
extern void func_L01_004A9490(Moby *, s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 func_L01_005B93B8(Moby *, Moby *);
extern void func_L00_005F3FC8(Moby *);
extern Motion *func_00476F70(s32);
extern s32 func_0047C548(s32);
extern s32 func_L01_004A8AA8(Moby *, Moby *);
extern void func_L01_004A8BB8(Moby *, s32);
extern void func_0047C5B8(Moby *);
extern void func_L01_005A5EB0(Moby *);
extern vu0_q func_L01_005A97B8(s32);
extern Moby *func_L01_004A72C0(Moby *, vu0_q);
extern void func_L01_004A7490(Moby *, Moby **, vu0_q *);
extern Motion *func_00476ED0(Moby *);
extern s32 func_00483D30(Moby *);
extern s32 func_L01_004A7770(Moby *);
extern void func_0047D970(Moby *, s32);
extern s32 func_L01_005A9B08(s32);
extern s32 message_index_find(s32);
extern s32 func_L01_005BB5A0(void *, s32, s32 *);
extern s32 func_0045E0A0(s16);
extern f32 math_sin(f32);
extern s32 func_00454480(s32, s32, f32);
extern void func_L01_004A7058(Moby *);
extern void func_00449A28(void *, void *, Moby *);
extern void func_L01_004A6128(Moby *, f32);
extern s32 func_00472E40(s32);
extern void func_L00_005EAF80(Moby *, s32, s32, vu0_q, f32);

/* A flag of one byte. As a plain u8 or s32 the compiler makes a compare of it; the disc has the branch and the mask. */
typedef struct Flag {
    u8 on;
} Flag;

/* The square of the distance between two points on the ground. */
static __inline__ f32 ground_distance(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    b = vu0_sub_xyz(a, b);
    sum[0] = vu0_sum_xy(vu0_mul(b, b));
    return vu0_read_x(sum[0]);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* A value that swings between 0 and 1. */
static __inline__ f32 swing(s32 period) {
    f32 wave = math_sin(game_frame_count % period / (f32)period * 6.2831855f - 3.1415927f);

    return (wave + 1.0f) * 0.5f + 0.0f;
}

/* A number of the object's own, to spread the work over the frames. */
static __inline__ s32 phase_of(const Moby *moby) {
    return (s32)moby >> 8;
}

/* It fell below the level's ground. */
static __inline__ s32 has_sunk(const Moby *moby, const Vars *vars) {
    return vec_z(moby->pos) < 0.0f && vars->f670 == 0;
}

/* Whether it is too far away, or stuck, and may be sent back. */
static __inline__ s32 is_lost(Moby *moby, const Vars *vars, s32 far) {
    Flag lost;

    lost.on = 0;
    if ((vars->f100 > 50 || (func_00476ED0(moby)->f4 & 0x400) || ground_distance(moby->pos, vars->f6F0) > 1600.0f || far) &&
        !vars->f670 && game_frame_count > 500 && !func_L00_005A1078() && moby->state != 24 && func_00476ED0(moby) != NULL &&
        !(func_00476ED0(moby)->f4 & 0x100) && vars->f6DC == 0 && func_L01_005A9B08(vars->slot)) {
        lost.on = 1;
    }
    return lost.on;
}

/* The update of a member of the player's squad, once a frame. */
s32 func_L01_0049E810(Moby *moby) {
    Vars *vars = moby->vars;
    Squad *squad = func_0047DE20();
    f32 before;
    s32 far;
    s32 speaking;

    if (game_frame_count == 0) {
        return 0;
    }
    if (moby->state == 0 && !func_L01_004A38C8(moby)) {
        return 0;
    }
    if (D_0021DE3C == 2) {
        moby->f31 = 0;
        moby->f34 |= 1;
        if (vars->shadow != NULL) {
            vars->shadow->f34 |= 1;
            vars->shadow->f31 = 0;
        }
        return 0;
    }
    moby->f31 = 1;
    moby->f34 &= ~1;
    if (vars->shadow != NULL) {
        vars->shadow->f34 &= ~1;
        vars->shadow->f31 = 1;
    }
    if (moby->state == 25) {
        squad_update();
        return 1;
    }
    if (func_L00_005A1078()) {
        func_00481888(moby);
        func_L01_004A3EB0(moby);
        return 0;
    }
    if (vars->f670 != moby->state) {
        vars->f670 = 0;
    }
    if (vars->f670) {
        vars->fE0 &= ~0x40;
    } else {
        vars->fE0 |= 0x40;
    }
    vars->f170 = 1.0f;
    if (vars->f2A3) {
        vars->f2A3--;
    }
    if (current_level == 11 && D_0021F218 == 2) {
        if (!func_004892E0(moby)) {
            vars->fE0 &= ~0x2000;
        } else {
            vars->fE0 |= 0x2000;
        }
    }
    before = vars->health;
    moby_handle_hit(moby);
    if (vars->health < before) {
        func_004E2EF0(21, 0, moby);
        if (vars->health > 0.0f) {
            func_L01_004A97E0(moby, before - vars->health);
        } else if (before - vars->health > vars->health * 0.25f) {
            func_L01_004A6488(moby, func_00472EB8(0.0f, 1.0f));
        }
    }
    if (moby->state == 22) {
        func_L01_005A7B30(moby, 9, 1, 1, 0);
    } else if (vars->health < vars->max_health) {
        func_L01_005A7B30(moby, 3, 1, 1, 0);
    } else {
        func_L01_005A7B30(moby, 3, 0, 1, 0);
    }
    if (vars->order != NULL && vars->order->kind != 11 && vars->order->kind != 3 && func_0047DBE0(11) &&
        squad->members[vars->slot ^ 1] != NULL && !(squad->f1E0[vars->slot ^ 1] & 1)) {
        func_L01_005A7B30(moby, 11, 1, 1, 0);
    }
    if (vars->f6AC != 0) {
        vars->f98 = 50;
    } else {
        vars->f98 = 10;
    }
    if (moby->state != 18 && vars->f730 != -1) {
        vars->f730 = -1;
        sound_stop_by_index(15, moby);
    } else if (vars->f73C != -1 && (moby->state != 15 || func_00483D08(moby) != 6)) {
        vars->f73C = -1;
        sound_stop_by_index(16, moby);
    }
    func_L01_00598028(moby, 24.0f, -1.0f, 0.0f);
    moby_update_tint(moby, 0);
    if (moby->f69 != 5) {
        func_L01_005AC970(moby, 3, -1);
    }
    squad_update();
    func_L01_004A6770(moby);
    if (vars->f683 != func_0047DDE8(vars->slot)) {
        func_L01_004A4A40(moby, func_0047DDE8(vars->slot));
    }
    if (vars->f684 != func_0047DD58(vars->slot)) {
        func_L01_004A4B00(moby, func_0047DD58(vars->slot));
    }
    if (moby->state == 22 || moby->state == 23) {
        return 1;
    }
    if (moby->f68 == 2 && moby->state != 11) {
        moby->f68 = moby->state;
        func_00489328(moby, 1.2f, 1.0f, 2.0f, 3.0f);
        func_00489398(moby, 0.028f, 0.028f, 0.6f, 0.6f, 0.6f, 0.6f, 0.6f);
    }
    if (vars->f679 == 1 && !vars->f682 && !func_L00_005A1078() && game_frame_count > 100) {
        func_L01_004A92C8(moby);
    }
    if ((game_frame_count & 15) == (phase_of(moby) & 15)) {
        func_L01_004A9490(moby, squad->f1C);
    }
    moby->pos = vu0_sub_z(moby->pos, vu0_load_x(vars->f760));
    if ((u8)has_sunk(moby, vars)) {
        func_00474368(moby, 11, -1);
    }
    vars->f120 = squad->f100;
    vars->f124 = squad->f28;
    func_L01_005B93B8(moby, NULL);
    if (vars->f6C4 != NULL) {
        vu0_q there = vars->f6C4->pos;

        if (dot(vu0_sub_xyz(moby->pos, there), vu0_sub_xyz(vars->f6F0, there)) > 0.0f) {
            func_L01_005B93B8(moby, vars->f6C4);
        }
    }
    if (moby->state != 24 && moby->f69 != 5) {
        func_L00_005F3FC8(moby);
    }
    if (vars->f320) {
        Motion *hit = func_00476F70(vars->f320);
        Moby *m, *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

        if (hit != NULL && hit->f0 <= 0.0f && (m = hit->source) != NULL && ((p1 = m->owner) != NULL ?
             ((p2 = p1->owner) != NULL ?
              ((p3 = p2->owner) != NULL ?
               ((p4 = p3->owner) != NULL ?
                ((p5 = p4->owner) != NULL ?
                 ((p6 = p5->owner) != NULL ?
                  ((p7 = p6->owner) != NULL ?
                   ((p8 = p7->owner) != NULL ? p8 : p7) : p6) : p5) : p4) : p3) : p2) : p1) : m) == moby &&
            func_0047C548(vars->f320) != 16) {
            func_L01_004A8BB8(moby, func_L01_004A8AA8(moby, hit->source));
            if (vars->f32E <= 0) {
                func_0047C5B8(moby);
            }
        }
    }
    if (moby->state == 5 && vars->f32E <= 0) {
        func_0047C5B8(moby);
    }
    func_L01_005A5EB0(moby);
    {
        vu0_q place = func_L01_005A97B8(vars->slot);

        if (ground_distance(place, vars->place) > 1.0f) {
            vars->place = place;
        }
    }
    vars->f6C4 = func_L01_004A72C0(moby, vars->place);
    if (vars->f6C4 != NULL) {
        func_L01_004A7490(moby, &vars->f6C4, &vars->place);
        if (vars->f6C4 != NULL) {
            vars->f6C4->f67 = 10;
        }
    }
    if (squad->f1 == 0) {
        f32 reach = 8.0f;
        Flag run;

        if (moby->f69 == 2) {
            reach = 12.0f;
        }
        if (vars->f6C4 != NULL) {
            reach += 3.2f;
        }
        run.on = 0;
        if (vars->f6A6 > 0 || ground_distance(vars->place, vars->f6F0) > reach * reach || current_hero->f25D4 == 14 ||
            current_hero->f25CC == 0x83 || (vars->f1C8 >= 0 && ((vars->fF8 >> vars->f1C8) & 1)) ||
            (func_00476ED0(moby)->f4 & 0x400)) {
            run.on = 1;
        }
        vars->run = run.on;
        if (run.on && moby->f69 < 3 && ground_distance(moby->pos, vars->place) < 1.0f) {
            vars->run = 0;
        }
        if (current_hero->f25CC == 0x98 || current_hero->f25CC == 0x31 || squad->f1F0) {
            vars->run = 1;
        }
    }
    if (current_level == 1) {
        Moby *ride = current_hero->f2EC;

        if (ride != NULL && ride->class_id == 0x2643) {
            const vu0_q *axes;
            f32 side;
            vu0_q sum, across;

            sum = vu0_scale_xyz(ride->axes[0], vu0_load_x(D_L01_00221D90));
            axes = ride->axes;
            side = D_L01_00221D94;
            across = axes[1];
            if (vars->slot) {
                side = -side;
            }
            sum = vu0_add_xyz(sum, vu0_scale_xyz(across, vu0_float_x(side)));
            sum = vu0_add_xyz(sum, vu0_scale_xyz(axes[2], vu0_load_x(D_L01_00221D98)));
            vars->place = vu0_add_xyz(sum, ride->pos);
            moby->vars->f758 = 0.5f;
            vars->run = 1;
        }
    }
    if ((game_frame_count & 31) == (phase_of(moby) & 31) && vars->health > 0.0f && vars->health < vars->max_health * 0.45f &&
        !func_00483D08(moby) && !func_00483D30(moby) && !func_L01_004A7770(moby) && !vars->f320 && vars->f3B8 == 3) {
        func_0047D970(moby, 0);
    }
    far = 0;
    if (squad->f1F0 > 8 && ground_distance(moby->pos, vars->place) > 4.0f) {
        far = 1;
    }
    if (far) {
        vars->f6DC = 0;
    }
    {
        if (is_lost(moby, vars, far)) {
            func_00474368(moby, 11, -1);
        }
    }
    speaking = 0;
    if (vars->line != -1) {
        s32 index = message_index_find(vars->line);

        if (index >= 0) {
            s32 playing;

            func_L01_005BB5A0(&D_002215D0, D_L01_0024AE3C[0], &playing);
            if (playing == (D_00221484[index].id & 0x7FFF)) {
                speaking = 1;
            } else if (!func_0045E0A0(vars->line)) {
                vars->line = -1;
            }
        } else {
            vars->line = -1;
        }
    }
    if (speaking) {
        moby->color = func_00454480(0xFFFFFFFF, 0x80404040, swing(15));
        func_00449A28(&D_00221318, func_L01_004A7058, moby);
    } else {
        moby->color = func_00454480(0x80808080, 0x80404040, swing(120));
    }
    if (vars->f689) {
        func_L01_004A6128(moby, 0.5f);
        if ((game_frame_count & 63) == (phase_of(moby) & 63) && func_00472E40(4)) {
            func_L01_004A6488(moby, func_00472EB8(0.25f, 0.75f));
        }
        if (moby->fBE & 4) {
            Motion *motion = func_00476F70((s32)moby);

            if (motion != NULL) {
                motion->f2A = 0;
                motion->f4 = 100;
                motion->f0 = motion->f4;
            }
            func_L00_005EAF80(moby, 0, 0x800, current_hero->pos, 1000.0f);
        }
    }
    return 1;
}
