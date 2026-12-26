/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct {
    vu0_q velocity;
    vu0_q impact;
    s32 player;
    s32 f24;
    s32 flags;
    f32 damage;
    f32 length;
    f32 full_length;
    f32 frame;
    s32 pad3C[2];
    Moby *skip;
    s16 life;
    u8 landed;
    u8 kind;
    s32 pad4C[3];
    s32 interval;
    f32 speed;
} ShotFlightVars;
struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    ShotFlightVars *vars;
    u8 padB0[8];
    Moby *parent;
    s16 kind;
    u8 flags;
};
typedef struct {
    u8 pad0[0x26E4];
    s32 inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *moby;
    u8 pad2EF4[0x2F14 - 0x2EF4];
    s32 owner;
} Player;
typedef struct {
    vu0_q direction;
    void *source;
    s32 flags;
    u8 b18;
    u8 level;
    u16 kind;
    f32 damage;
    s32 pad20[2];
    s32 f28;
} ShotDamageRecord;
typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    s32 surface;
    vu0_q position;
} Hit;

extern s32 game_frame_count;
f32 damage_bonus_per_mod = 0.4f;
extern s32 draw_callbacks[2];
extern u8 *D_002214F4;
extern Hit trace_result;
extern Moby *coll_hit_moby[];
extern vu0_q collision_hit_point;
extern Player *hero_pointers_pal[];
extern u8 hero_list_full_pal[];

extern s32 timer_tick_short(s16 *);
extern void moby_delete_pal(Moby *);
extern void damage_record_init_pal(void *, void *, s32, vu0_q, f32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern void player_mobys_restore_collision_except(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void func_00474368(void *, s32, s32);
extern void player_mobys_clear_collision(void);
extern void shot_explode(Moby *);
extern void comet_update(Moby *);
extern void shot_spawn_impact_sparks(vu0_q *, void *);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void shot_draw_layers(void *);

static inline s32 enter_state(Moby *moby)
{
    s32 first = (moby->flags ^ 1) & 1;

    if (first != 0) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

/* The last moby up the chain of parents, eight steps at most. */
static inline s32 owner_of(s32 index)
{
    if (index >= 0 && hero_pointers_pal[index] != 0) {
        index = hero_pointers_pal[index]->owner;
    } else {
        index = -1;
    }
    return index;
}

static inline s32 is_pod(Moby *m)
{
    s32 r = 0;

    if (m != 0 && m->state != 0xFE && m->state != 0xFD && (m->kind == 0x186D || m->kind == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

static inline s32 in_state(Moby *m, s32 state)
{
    return m->state == state;
}

static inline s32 trace(vu0_q *from, vu0_q *to, s32 mode, Moby *skip, void *damage, s32 index)
{
    s32 hit;

    player_mobys_restore_collision_except(owner_of(index));
    hit = coll_test_line(from, to, mode, skip, damage);
    if (hit != 0) {
        if (is_pod(trace_result.moby) && in_state(trace_result.moby, 3)) {
            func_00474368(trace_result.moby, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return hit;
}

static inline f32 distance(vu0_q a, vu0_q b)
{
    vu0_q saved[2];
    vu0_q gap = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(gap, gap), vu0_ones()), saved));
}

static inline s32 is_outside(vu0_q p)
{
    s32 r = 0;

    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f || vec_z(p) < 2.0f || vec_z(p) > 1021.0f) {
        r = 1;
    }
    return (u8)r;
}

/* Moves a shot, tests every few frames what lies in front of it and starts its impact there. The shot goes when its time
   is over or when it leaves the world. */
void shot_update(Moby *moby)
{
    ShotFlightVars *vars = moby->vars;
    s32 acc;

    if (moby->state == 0) {
        if (!enter_state(moby)) {
            vu0_q step = vars->velocity;

            moby->position = vu0_add_xyz(moby->position, step);
        }
        if (timer_tick_short(&vars->life)) {
            moby_delete_pal(moby);
            return;
        }
        if (vars->landed == 0 && (game_frame_count + (((u8 *)moby - D_002214F4) >> 8)) % vars->interval == 0) {
            vu0_q end;

            if (vars->length < vars->full_length) {
                vars->length = vars->full_length < vars->length + vars->speed ? vars->full_length : vars->length + vars->speed;
            }
            if (vars->speed > vars->length) {
                end = vars->velocity;
            } else {
                end = vu0_resize_at(&vars->velocity, vars->length);
            }
            if (vars->interval >= 3) {
                end = vu0_add_xyz(end, vu0_scale_xyz(vars->velocity, vu0_const_x(0x40000000)));
            }
            end = vu0_add_xyz(end, moby->position);
            {
                vu0_q direction = vu0_resize_at_acc(&vars->velocity, 1.5f, &acc);
                ShotDamageRecord damage;
                Moby *source = moby->parent != 0 && moby->parent->state != 0xFE && moby->parent->state != 0xFD ? moby->parent : moby;
                s32 level;

                damage_record_init_pal(&damage, source, vars->flags, direction, vars->damage);
                damage.f28 = vars->f24;
                level = 1;
                damage.level = level;
                if (vars->kind == 6) {
                    Player *owner = 0;
                    Moby *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;
                    Player *player = hero_pointers_pal[0];
                    s32 i;

                    for (i = 0; i < 10; player = hero_pointers_pal[++i]) {
                        if (player != 0) {
                            Moby *top = player->moby;

                            if ((p1 = moby->parent) != 0 ?
                                ((p2 = p1->parent) != 0 ?
                                ((p3 = p2->parent) != 0 ?
                                ((p4 = p3->parent) != 0 ?
                                ((p5 = p4->parent) != 0 ?
                                ((p6 = p5->parent) != 0 ?
                                ((p7 = p6->parent) != 0 ?
                                ((p8 = p7->parent) != 0 ? top == p8
                                : top == p7) : top == p6) : top == p5) : top == p4) : top == p3) : top == p2) : top == p1)
                                : top == moby) {
                                owner = player;
                            }
                        }
                    }
                    if (owner != 0) {
                        level = alpha_mod_installed_count(owner->inventory, 9, 4);

                        if (level > 0) {
                            damage.flags |= 0x20;
                            damage.level += level;
                            damage.direction = vu0_scale_xyz(damage.direction, vu0_float_x((level * damage_bonus_per_mod + 1.0f) * 0.5f));
                        }
                    }
                }
                if (trace(&moby->position, &end, 0x1000, moby->parent, &damage, vars->player)
                    && (vars->skip == 0 || coll_hit_moby[0] != vars->skip)) {
                    if (moby->parent != 0 && moby->parent->kind == 0x20EC) {
                        Player *player = hero_pointers_pal[0];
                        s32 i;

                        for (i = 0; i < 10; player = hero_pointers_pal[++i]) {
                            if (player != 0 && player->moby == trace_result.moby) {
                                moby->parent->flags |= 4;
                            }
                        }
                    }
                    vars->landed = 1;
                    vars->impact = collision_hit_point;
                    vars->life = ((s32)(distance(moby->position, vars->impact) / vars->speed) * 5 + 2) / 6;
                    if (vars->kind == 2) {
                        shot_explode(moby);
                    } else if (coll_hit_moby[0] == 0) {
                        comet_update(moby);
                    } else {
                        shot_spawn_impact_sparks(&vars->impact, hero_list_full_pal);
                    }
                }
            }
        }
        vars->frame += 0.120000005f;
        if (vars->frame >= 4.0f) {
            vars->frame -= 4.0f;
        }
        callback_list_append_pal(draw_callbacks, shot_draw_layers, moby);
    }
    if (is_outside(moby->position)) {
        moby_delete_pal(moby);
    }
}
