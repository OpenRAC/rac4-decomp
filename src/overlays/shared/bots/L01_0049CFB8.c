/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    s32 kind;
} Order;

typedef struct {
    u8 pad000[0x50];
    f32 health;
    s32 maxHealth;
    u8 pad058[0x40];
    s32 f98;
    u8 pad09C[0x44];
    s32 fE0;
    u8 pad0E4[0x14];
    s32 fF8;
    u8 pad0FC[4];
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
    Moby *prey;
    u8 pad324[0xA];
    s16 f32E;
    u8 pad330[0x88];
    s16 f3B8;
    u8 pad3BA[0x2B6];
    u8 f670;
    u8 pad671;
    u8 slot;
    u8 pad673[2];
    u8 running;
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
    Moby *cover;
    Moby *f6C8;
    u8 pad6CC[8];
    s32 text;
    u8 pad6D8[4];
    s32 f6DC;
    u8 pad6E0[0x10];
    vu0_q home;
    u8 pad700[0x10];
    vu0_q goal;
    u8 pad720[0x10];
    s32 f730;
    u8 pad734[8];
    s32 f73C;
    u8 pad740[0x18];
    f32 f758;
    u8 pad75C[4];
    f32 drop;
} Vars;

struct Moby {
    u8 pad00[0x10];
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
    s16 kind;
    u8 flags;
    u8 padBF;
    vu0_q axes[3];
};

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad002[0x1A];
    s32 f1C;
    u8 pad020[8];
    s32 f28;
    u8 pad02C[0xD4];
    u8 f100[0xD0];
    Moby *members[4];
    s32 f1E0[4];
    s32 idle;
} Squad;

typedef struct {
    f32 now;
    s32 most;
    u8 pad08[0x10];
    Moby *source;
    u8 pad1C[0xE];
    s16 f2A;
} Health;

typedef struct {
    s32 f0;
    s32 flags;
} Motion;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q pos;
    u8 pad00B0[0x23C];
    Moby *ride;
    u8 pad02F0[0x22DC];
    s32 state;
    s32 f25D0;
    s32 f25D4;
} Hero;

typedef struct {
    u8 pad00[0x1C];
    s32 handle;
} Voice;

typedef struct {
    u8 pad00[0xC];
    u16 sound;
    u8 pad0E[2];
} Message;

typedef struct {
    u8 on;
} Flag;

extern s32 game_state;
extern s32 game_frame_count;
extern s32 current_level;
extern Hero *current_hero;
extern s32 current_mission;
f32 D_00221CE0[2] = {-1.0f, 2.5f};
extern f32 D_00221CE8;
extern s32 D_00222A98[2];
extern Message *D_00222C24;
extern s32 D_00222DF8[2];
extern Voice D_0024AD20[];

extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern f32 math_sin(f32);
extern s32 color_mix(s32, s32, f32);
extern s32 func_0045D888(s16);
extern s32 message_index_find(s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern Motion *func_004765F0(Moby *);
extern Health *func_00476690(Moby *);
extern void moby_update_tint(Moby *, s32);
extern s16 func_0047BC10(Moby *);
extern void func_0047BC80(Moby *);
extern void func_0047D038(Moby *, s32);
extern s32 func_0047D2A8(s32);
extern s32 func_0047D420(s32);
extern s32 func_0047D4B0(s32);
extern Squad *func_0047D4E8(void);
extern s32 func_00480F40(Moby *);
extern s32 moby_get_action(Moby *);
extern s32 func_00483368(Moby *);
extern s32 func_00488828(Moby *);
extern void func_00488870(Moby *, f32, f32, f32, f32);
extern void func_004888E0(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 func_L00_005A00F8(void);
extern void func_L00_005E85D0(Moby *, f32, s32, s32, vu0_q);
extern void func_L00_005F15B8(Moby *);
extern void func_L00_0061E5D0(Moby *, s32, s32);
extern s32 func_L01_004A1F90(Moby *);
extern s32 func_L01_004A2570(Moby *);
extern void func_L01_004A3100(Moby *, s32);
extern void func_L01_004A31C0(Moby *, s32);
extern void func_L01_004A47E8(Moby *, f32);
extern void func_L01_004A4B08(Moby *, f32);
extern void func_L01_004A4DF0(Moby *);
extern void func_L01_004A56E8(Moby *);
extern Moby *func_L01_004A5950(Moby *, vu0_q);
extern void func_L01_004A5B20(Moby *, Moby **, vu0_q *);
extern s32 func_L01_004A5E00(Moby *);
extern s32 func_L01_004A7068(Moby *, Moby *);
extern void func_L01_004A7178(Moby *, s32);
extern void func_L01_004A7888(Moby *);
extern void func_L01_004A7A50(Moby *, s32);
extern void func_L01_004A7DA0(Moby *, f32);
extern s32 func_L01_00593D50(Moby *, f32, f32, f32);
extern void func_L01_005A1B38(Moby *);
extern void func_L01_005A37B8(Moby *, s32, s32, s32, s32);
extern vu0_q func_L01_005A5440(u32);
extern s32 func_L01_005A5790(s32);
extern void squad_update(void);
extern s32 moby_handle_hit(Moby *);
extern s32 func_L01_005B4EB0(Moby *, Moby *);
extern s32 func_L01_005B6FC8(void *, s32, s32 *);

/* The last of the owners of a moby, following at most eight of them. */
#define TOP(o) \
    ((o)->owner != NULL \
     ? ((o)->owner->owner != NULL \
        ? ((o)->owner->owner->owner != NULL \
           ? ((o)->owner->owner->owner->owner != NULL \
              ? ((o)->owner->owner->owner->owner->owner != NULL \
                 ? ((o)->owner->owner->owner->owner->owner->owner != NULL \
                    ? ((o)->owner->owner->owner->owner->owner->owner->owner != NULL \
                       ? ((o)->owner->owner->owner->owner->owner->owner->owner->owner != NULL ? (o)->owner->owner->owner->owner->owner->owner->owner->owner : (o)->owner->owner->owner->owner->owner->owner->owner) \
                       : (o)->owner->owner->owner->owner->owner->owner) \
                    : (o)->owner->owner->owner->owner->owner) \
                 : (o)->owner->owner->owner->owner) \
              : (o)->owner->owner->owner) \
           : (o)->owner->owner) \
        : (o)->owner) \
     : (o))

/* The square of the distance between two points on the ground. */
static inline f32 ground_distance(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    a = vu0_sub_xyz(a, b);
    sum[0] = vu0_sum_xy(vu0_mul(a, a));
    return vu0_read_x(sum[0]);
}

/* The dot product of two vectors. */
static inline f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    s32 acc;

    sum[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(sum[0]);
}

/* Whether a member of the squad has fallen out of the level. */
static inline u8 has_fallen(Moby *moby, Vars *vars) {
    Flag result;

    result.on = 0;
    if (vec_z(moby->pos) < 0.0f) {
        result.on = vars->f670 == 0;
    }
    return result.on;
}

/* A value that swings between zero and one, once in a number of frames. */
static inline f32 pulse(s32 period) {
    return (math_sin((f32)(game_frame_count % period) / (f32)period * 6.2831855f - 3.1415927f) + 1.0f) * 0.5f + 0.0f;
}

/* The offset to the side of a slot of the squad: the second one is on the other side. */
static inline f32 side_of(Vars *vars, f32 side) {
    if (vars->slot != 0) {
        side = -side;
    }
    return side;
}

/* The square of the distance from the home of a member to its goal. */
static inline f32 goal_distance(const Vars *vars) {
    vu0_q home = vars->home;

    return ground_distance(vars->goal, home);
}

/* Whether a member of the squad has to run to its goal. */
static inline s32 has_to_run(Moby *moby, Vars *vars, f32 reach) {
    s32 result = 0;

    if (vars->f6A6 > 0 || goal_distance(vars) > reach * reach || current_hero->f25D4 == 14 ||
        current_hero->state == 0x83 || (vars->f1C8 >= 0 && ((vars->fF8 >> vars->f1C8) & 1)) ||
        (func_004765F0(moby)->flags & 0x400)) {
        result = 1;
    }
    return result;
}

/* Whether the squad has stood still for a while and the member is not where it should be. */
static inline s32 is_left_behind(Moby *moby, Vars *vars, Squad *squad) {
    s32 result = 0;

    if (squad->idle > 10 && ground_distance(moby->pos, vars->goal) > 4.0f) {
        result = 1;
    }
    return result;
}

/* Whether a member of the squad should be brought back to the player. */
static inline u8 has_to_return(Moby *moby, Vars *vars, s32 left) {
    Flag result;

    result.on = 0;
    if ((vars->f100 > 60 || (func_004765F0(moby)->flags & 0x400) || ground_distance(moby->pos, vars->home) > 1600.0f || left) &&
        vars->f670 == 0 && game_frame_count > 600 && !func_L00_005A00F8() && moby->state != 0x18 && func_004765F0(moby) != 0 &&
        !(func_004765F0(moby)->flags & 0x100) && vars->f6DC == 0 && func_L01_005A5790(vars->slot)) {
        result.on = 1;
    }
    return result.on;
}

/* Updates what a member of the player's squad does in every state: its orders, target, goal, health and colour. Returns 0 when nothing else is to be done. */
s32 func_L01_0049CFB8(Moby *moby) {
    Vars *vars = moby->vars;
    Squad *squad = func_0047D4E8();
    f32 health;
    s32 left;
    s32 speaking;
    vu0_q spot;

    if (game_frame_count == 0) {
        return 0;
    }
    if (moby->state == 0 && !func_L01_004A1F90(moby)) {
        return 0;
    }
    if (game_state == 2) {
        moby->f31 = 0;
        moby->f34 |= 1;
        if (vars->f6C8 != 0) {
            vars->f6C8->f34 |= 1;
            vars->f6C8->f31 = 0;
        }
        return 0;
    }
    moby->f31 = 1;
    moby->f34 &= 0xFFFE;
    if (vars->f6C8 != 0) {
        vars->f6C8->f34 &= 0xFFFE;
        vars->f6C8->f31 = 1;
    }
    if (moby->state == 0x19) {
        squad_update();
        return 1;
    }
    if (func_L00_005A00F8()) {
        func_00480F40(moby);
        func_L01_004A2570(moby);
        return 0;
    }
    if (vars->f670 != moby->state) {
        vars->f670 = 0;
    }
    if (vars->f670 != 0) {
        vars->fE0 &= ~0x40;
    } else {
        vars->fE0 |= 0x40;
    }
    vars->f170 = 1.0f;
    if (vars->f2A3 != 0) {
        vars->f2A3--;
    }
    if (current_level == 11 && current_mission == 2) {
        if (func_00488828(moby) == 0) {
            vars->fE0 &= ~0x2000;
        } else {
            vars->fE0 |= 0x2000;
        }
    }
    health = vars->health;
    moby_handle_hit(moby);
    if (vars->health < health) {
        sound_play_moby(0x15, 0, moby);
        if (vars->health > 0.0f) {
            func_L01_004A7DA0(moby, health - vars->health);
        } else if (health - vars->health > vars->health * 0.25f) {
            func_L01_004A4B08(moby, rand_range(0.0f, 1.0f));
        }
    }
    if (moby->state == 0x16) {
        func_L01_005A37B8(moby, 9, 1, 1, 0);
    } else if (vars->health < (f32)vars->maxHealth) {
        func_L01_005A37B8(moby, 3, 1, 1, 0);
    } else {
        func_L01_005A37B8(moby, 3, 0, 1, 0);
    }
    if (vars->order != 0 && vars->order->kind != 11 && vars->order->kind != 3 && func_0047D2A8(11)) {
        s32 other = vars->slot ^ 1;

        if (squad->members[other] != 0 && !(squad->f1E0[other] & 1)) {
            func_L01_005A37B8(moby, 11, 1, 1, 0);
        }
    }
    if (vars->f6AC != 0) {
        vars->f98 = 50;
    } else {
        vars->f98 = 10;
    }
    if (moby->state != 0x12 && vars->f730 != -1) {
        vars->f730 = -1;
        sound_stop_by_index(15, moby);
    } else if (vars->f73C != -1 && (moby->state != 15 || moby_get_action(moby) != 6)) {
        vars->f73C = -1;
        sound_stop_by_index(16, moby);
    }
    func_L01_00593D50(moby, 24.0f, -1.0f, 0.0f);
    moby_update_tint(moby, 0);
    if (moby->f69 != 5) {
        func_L00_0061E5D0(moby, 3, -1);
    }
    squad_update();
    func_L01_004A4DF0(moby);
    if (vars->f683 != func_0047D4B0(vars->slot)) {
        func_L01_004A3100(moby, func_0047D4B0(vars->slot));
    }
    if (vars->f684 != func_0047D420(vars->slot)) {
        func_L01_004A31C0(moby, func_0047D420(vars->slot));
    }
    if (moby->state == 0x16 || moby->state == 0x17) {
        return 1;
    }
    if (moby->f68 == 2 && moby->state != 11) {
        moby->f68 = moby->state;
        func_00488870(moby, 1.2f, 1.0f, 2.0f, 3.0f);
        func_004888E0(moby, 0.019444445f, 0.019444445f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f);
    }
    if (vars->f679 == 1 && vars->f682 == 0 && !func_L00_005A00F8() && game_frame_count > 120) {
        func_L01_004A7888(moby);
    }
    if ((game_frame_count & 0xF) == (((s32)moby >> 8) & 0xF)) {
        func_L01_004A7A50(moby, squad->f1C);
    }
    moby->pos = vu0_sub_z(moby->pos, vu0_load_x(vars->drop));
    if (has_fallen(moby, vars)) {
        moby_set_state(moby, 11, -1);
    }
    vars->f120 = squad->f100;
    vars->f124 = squad->f28;
    func_L01_005B4EB0(moby, 0);
    if (vars->cover != 0) {
        vu0_q at = vars->cover->pos;

        if (dot(vu0_sub_xyz(moby->pos, at), vu0_sub_xyz(vars->home, at)) > 0.0f) {
            func_L01_005B4EB0(moby, vars->cover);
        }
    }
    if (moby->state != 0x18 && moby->f69 != 5) {
        func_L00_005F15B8(moby);
    }
    if (vars->prey != 0) {
        Health *hit = func_00476690(vars->prey);

        if (hit != 0 && hit->now <= 0.0f && hit->source != 0 && TOP(hit->source) == moby && func_0047BC10(vars->prey) != 16) {
            func_L01_004A7178(moby, func_L01_004A7068(moby, hit->source));
            if (vars->f32E <= 0) {
                func_0047BC80(moby);
            }
        }
    }
    if (moby->state == 5 && vars->f32E <= 0) {
        func_0047BC80(moby);
    }
    func_L01_005A1B38(moby);
    spot = func_L01_005A5440(vars->slot);
    if (ground_distance(spot, vars->goal) > 1.0f) {
        vars->goal = spot;
    }
    vars->cover = func_L01_004A5950(moby, vars->goal);
    if (vars->cover != 0) {
        func_L01_004A5B20(moby, &vars->cover, &vars->goal);
        if (vars->cover != 0) {
            vars->cover->f67 = 10;
        }
    }
    if (squad->f1 == 0) {
        f32 reach = 8.0f;
        s32 run;

        if (moby->f69 == 2) {
            reach = 12.0f;
        }
        if (vars->cover != 0) {
            reach += 3.2f;
        }
        run = has_to_run(moby, vars, reach);
        vars->running = run;
        if ((u8)run && moby->f69 < 3 && ground_distance(moby->pos, vars->goal) < 1.0f) {
            vars->running = 0;
        }
        if (current_hero->state == 0x98 || current_hero->state == 0x31 || squad->idle != 0) {
            vars->running = 1;
        }
    }
    if (current_level == 1) {
        Moby *ride = current_hero->ride;

        if (ride != 0 && ride->kind == 0x2643) {
            vu0_q place = vu0_scale_xyz(ride->axes[0], vu0_load_x(D_00221CE0[0]));
            vu0_q *axes = ride->axes;

            place = vu0_add_xyz(place, vu0_scale_xyz(axes[1], vu0_float_x(side_of(vars, D_00221CE0[1]))));
            place = vu0_add_xyz(place, vu0_scale_xyz(axes[2], vu0_load_x(D_00221CE8)));
            place = vu0_add_xyz(place, ride->pos);
            vars->goal = place;
            moby->vars->f758 = 0.5f;
            vars->running = 1;
        }
    }
    if ((game_frame_count & 0x1F) == (((s32)moby >> 8) & 0x1F) && vars->health > 0.0f && vars->health < (f32)vars->maxHealth * 0.45f &&
        !moby_get_action(moby) && !func_00483368(moby) && !func_L01_004A5E00(moby) && vars->prey == 0 && vars->f3B8 == 3) {
        func_0047D038(moby, 0);
    }
    left = is_left_behind(moby, vars, squad);
    if (left) {
        vars->f6DC = 0;
    }
    if (has_to_return(moby, vars, left)) {
        moby_set_state(moby, 11, -1);
    }
    speaking = 0;
    if (vars->text != -1) {
        s32 row = message_index_find(vars->text);
        s32 sound;

        if (row >= 0) {
            func_L01_005B6FC8(D_00222DF8, D_0024AD20[0].handle, &sound);
            if (sound == (D_00222C24[row].sound & 0x7FFF)) {
                speaking = 1;
            } else if (func_0045D888(vars->text) == 0) {
                vars->text = -1;
            }
        } else {
            vars->text = -1;
        }
    }
    if (speaking) {
        moby->color = color_mix(0xFFFFFFFF, 0x80404040, pulse(15));
        callback_list_append(D_00222A98, func_L01_004A56E8, moby);
    } else {
        moby->color = color_mix(0x80808080, 0x80404040, pulse(120));
    }
    if (vars->f689 != 0) {
        func_L01_004A47E8(moby, 0.5f);
        if ((game_frame_count & 0x3F) == (((s32)moby >> 8) & 0x3F) && rand_below(4)) {
            func_L01_004A4B08(moby, rand_range(0.25f, 0.75f));
        }
        if (moby->flags & 4) {
            Health *own = func_00476690(moby);

            if (own != 0) {
                own->f2A = 0;
                own->most = 100;
                own->now = own->most;
            }
            func_L00_005E85D0(moby, 1000.0f, 0, 0x800, current_hero->pos);
        }
    }
    return 1;
}
