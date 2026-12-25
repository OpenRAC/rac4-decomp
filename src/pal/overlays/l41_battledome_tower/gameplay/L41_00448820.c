/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Class;
typedef struct {
    s32 id;
    u8 pad004[0x2E8];
    Moby *near;
    u8 pad2F0[0x31F0 - 0x2F0];
} Player;
typedef struct {
    s32 kind;
    Player *hero;
    s32 color;
    s32 faded;
    s32 item;
    s32 f14;
    Moby *spawned;
    Moby *second;
    f32 alpha;
    f32 angle;
    u8 f28[4];
    s16 asked;
    s16 team;
    u8 joint;
    u8 on;
    u8 pad32[0xE];
    vu0_q turn;
    vu0_q size;
    u8 pad60[0x14];
    u8 owner;
    u8 f75;
    s16 life;
    s32 delay;
    s32 taken;
    s32 f80;
    f32 grow;
    s32 f88;
    s32 stamp;
} WeaponPadUpdateVars;
struct Moby {
    vu0_q sphere;
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *cls;
    u8 pad28[8];
    u8 radius;
    u8 visible;
    u8 pad32[2];
    u16 flags;
    u16 modes;
    u8 pad38[0x2C];
    u8 f64;
    u8 f65;
    u8 pad66[4];
    u16 age;
    u8 pad6C[8];
    u16 icon;
    u8 pad76[0x98 - 0x76];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    WeaponPadUpdateVars *vars;
    u8 padB0[0xE];
    u8 entered;
};
typedef struct {
    u8 pad0[0x218];
    s32 time;
} GameClock;
typedef struct {
    u8 pad0[0x2F];
    u8 f2F;
} Rules;
typedef struct {
    s32 color;
    s32 faded;
} Pair;

extern GameClock D_001721E0;
extern s32 *hero_count_ptr;
extern Rules *match_rules;
extern s32 D_00220568;
u16 weapon_pad_mod_icons[4] = {0x20, 0x80, 0x10, 0x40};
extern s32 D_00222618;
extern Player D_00347AA0[];
extern Pair team_colors[];

extern s32 func_0047C6F8(vu0_q, f32, f32 *);
extern s32 func_L00_005CD6E0(Moby *);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void func_0046CFF8(Moby *, s32, void *);
extern void func_L41_004496D8(Moby *);
extern void func_L01_006B9310(Moby *, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern void func_0046C6B0(Moby *);
extern s32 timer_tick_short(s16 *);
extern void func_L41_00449918(Moby *);
extern s32 func_L41_00447608(Moby *, Player *);
extern s32 func_L41_00447CD0(Moby *);
extern void func_L41_00447CF8(Moby *, s32, s32);
extern void func_00449A28(void *, void (*)(void *), void *);
extern void func_L41_00448F98(void *);
extern f32 func_00476080(f32 *, f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern void func_L01_005A45A0(Moby *, void *, s32, s32, f32);
extern void func_0046D0B0(Moby *, void *);
extern f32 func_00454328(f32, f32);

static inline s32 enter_state(Moby *moby)
{
    s32 first = (moby->entered ^ 1) & 1;

    if (first != 0) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

static inline void settle(Moby *moby)
{
    s32 solid = moby->collision != 0;
    f32 z;

    moby->collision = 0;
    z = collision_ground_height(moby->position, 0, 0, 1.0f, 32.0f);
    moby->position = vu0_set_z(moby->position, vu0_float_x(z));
    if (solid) {
        moby->collision = moby->cls->f10;
    }
}

static inline s32 now(const GameClock *clock)
{
    return clock->time;
}

static inline void next_item(Moby *moby, WeaponPadUpdateVars *vars)
{
    s32 item = now(&D_001721E0) / 2000 % 4;

    moby->icon = weapon_pad_mod_icons[item];
    vars->item = item;
}

/* A pickup on its pad: waits for a hero to take it, comes back after its delay, and shows its icon in the owner's colour. */
void func_L41_00448820(Moby *moby)
{
    WeaponPadUpdateVars *vars = moby->vars;
    s32 is_near;
    s32 i;
    Player *player;

    if (moby->age < 0x7FFD) moby->age++;
    if (func_0047C6F8(vu0_set_w(moby->position, vu0_w_const(0x4000)), moby->radius, 0) == -1) {
        vars->asked = 0;
    }
    is_near = func_L00_005CD6E0(moby);
    switch (moby->state) {
    case 0:
        if (match_rules->f2F == 0) {
            func_0046C6B0(moby);
            return;
        }
        vars->hero = 0;
        vars->owner = 10;
        vars->color = team_colors[10].color;
        vars->faded = team_colors[10].faded;
        moby->modes = (moby->modes & 0xD7FF) | 0xD000;
        if (vars->delay == 0) vars->delay = 30;
        switch (vars->kind) {
        case 1:
            vars->delay = 60;
            break;
        case 2:
            vars->delay = 60;
            break;
        }
        vars->delay *= 1000;
        vars->taken = 0;
        vars->stamp = D_00220568;
        vars->asked = 0;
        vars->f88 = 0;
        moby->f64 = 0;
        moby->f65 = 10;
        settle(moby);
        if (vars->on == 0) func_0046CFF8(moby, 0, &vars->joint);
        if (vars->spawned == 0) func_L41_004496D8(moby);
        func_L01_006B9310(moby, -1, 1);
        func_00474368(moby, 1, -1);
        break;
    case 1:
        if (vars->kind == 3 && vars->item == 0) {
            func_0046C6B0(moby);
            return;
        }
        if (vars->spawned != 0) timer_tick_short(&vars->life);
        func_L41_00449918(moby);
        if (vars->hero != 0) {
            if (vars->hero->near != moby) vars->hero = 0;
        } else {
            s32 since_taken = now(&D_001721E0) - vars->taken;
            if ((vars->delay < since_taken || vars->taken == 0) && vars->spawned == 0) func_L41_004496D8(moby);
            for (i = 0, player = D_00347AA0; i < *hero_count_ptr; i++, player = &D_00347AA0[i]) {
                if (is_near != 0 && func_L41_00447608(moby, player) && (vars->delay < since_taken || vars->taken == 0)) {
                    if (vars->asked == 0) {
                        if (!func_L41_00447CD0(moby)) {
                            if (vars->kind == 5) next_item(moby, vars);
                            func_L41_00447CF8(moby, player->id, vars->item);
                        }
                        break;
                    }
                } else {
                    vars->asked = 0;
                }
            }
        }
        break;
    case 2:
        if (enter_state(moby)) vars->alpha = 0.0f;
        if (vars->alpha < 0.85f) {
            func_00449A28(&D_00222618, func_L41_00448F98, moby);
            func_00476080(&vars->alpha, 0.85f, 0.036000002f);
        } else {
            func_00474368(moby, 1, -1);
        }
        break;
    }
    switch (vars->kind) {
    case 1:
        moby->icon = 8;
        break;
    case 2:
        moby->icon = 4;
        break;
    case 3:
    case 4:
        moby->icon = 0;
        break;
    case 5: {
        s32 since_taken = now(&D_001721E0) - vars->taken;
        if (vars->taken == 0 || vars->delay < since_taken) next_item(moby, vars);
        break;
    }
    }
    if (moby->visible) {
        f32 fade = 1.0f;
        s32 since_taken = now(&D_001721E0) - vars->taken;
        s32 color;

        if (vars->taken != 0) {
            if (vars->delay < since_taken) {
                fade = since_taken - vars->delay;
                if (fade > 1000.0f) fade = 1000.0f;
                fade /= 1000.0f;
            } else {
                f32 past = since_taken;

                if (past > 1000.0f) past = 1000.0f;
                fade -= past / 1000.0f;
            }
        }
        color = func_00454480(vars->faded, vars->color, fade);
        func_L01_005A45A0(moby, vars->f28, color, vars->faded, 0.12566371f);
        if (moby->icon != 0) {
            if (vars->on == 0) func_0046CFF8(moby, 0, &vars->joint);
            if (is_near != 0 && (vars->kind == 1 || vars->kind == 2 || vars->kind == 5 || vars->spawned != 0)) {
                f32 size = 0.0f;
                s32 since_taken = now(&D_001721E0) - vars->taken;
                if (vars->taken == 0 || vars->delay < since_taken) size = 1.0f;
                vars->size = vu0_set_x(vars->size, vu0_float_x(size));
            } else {
                vars->size = vu0_set_x(vars->size, vu0_const_x(0));
            }
            vars->turn = vu0_axis_quat_of(2, vars->angle);
            moby->flags &= ~0x40;
        } else if (vars->on != 0) {
            func_0046D0B0(moby, &vars->joint);
        }
    } else {
        if (vars->on != 0) func_0046D0B0(moby, &vars->joint);
        moby->flags |= 0x40;
    }
    vars->angle = func_00454328(vars->angle, -0.06981318f);
}
