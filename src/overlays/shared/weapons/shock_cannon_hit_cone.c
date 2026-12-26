/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x26E4];
    s32 inventory;
} Player;

typedef struct {
    vu0_q dir;
    u8 pad10[0x20];
    vu0_q pos;
    Player *player;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[8];
    Moby *parent;
    u8 padBC[0x3C];
    f32 heading;
};

typedef struct {
    vu0_q push;
    s32 source_moby;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 source_class;
    f32 amount;
    s32 f20;
    u8 pad24[4];
    s32 f28;
} DamageRecord;

extern s32 multiplayer_match_mode;
extern f32 damage_bonus_per_mod;
extern Moby *sphere_hit_mobys[];
extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern void moby_damage_queue(Moby *, DamageRecord *);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, vu0_q *, f32);
extern f32 weapon_get_distance_damage(Player *, s32, f32, f32, f32);

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* The dot product of two vectors, as an output. */
static __inline__ void dot_to(f32 *out, vu0_q a, vu0_q b) {
    *out = dot(a, b);
}

/* The angle of the way from one place to another, seen from above. */
static __inline__ void angle_between(f32 *angle, const vu0_q *to, const vu0_q *from) {
    *angle = math_atan2(vec_x(*to) - vec_x(*from), vec_y(*to) - vec_y(*from));
}

/* The push along x and y: the cosine and the sine of the angle times the force. */
static __inline__ void flat_push(f32 *x, f32 *y, const f32 *lanes, f32 force) {
    *x = lanes[1] * force;
    *y = lanes[0] * force;
}

/* Reads the parent of a moby. */
static __inline__ void read_parent(Moby **parent, const Moby *m) {
    *parent = m->parent;
}

/* The last moby up the chain of parents, eight steps at most. */
static __inline__ Moby *root_of(Moby *m) {
    Moby *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    return (read_parent(&p1, m), p1) == 0 ? m
         : (read_parent(&p2, p1), p2) == 0 ? p1
         : (read_parent(&p3, p2), p3) == 0 ? p2
         : (read_parent(&p4, p3), p4) == 0 ? p3
         : (read_parent(&p5, p4), p5) == 0 ? p4
         : (read_parent(&p6, p5), p6) == 0 ? p5
         : (read_parent(&p7, p6), p7) == 0 ? p6
         : (read_parent(&p8, p7), p8) == 0 ? p7 : p8;
}

/* The place of the last moby up the chain of parents. */
static __inline__ vu0_q *root_place(Moby *m) {
    Moby *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    return ((p1 = m->parent) != 0) ?
           (((p2 = p1->parent) != 0) ?
            (((p3 = p2->parent) != 0) ?
             (((p4 = p3->parent) != 0) ?
              (((p5 = p4->parent) != 0) ?
               (((p6 = p5->parent) != 0) ?
                (((p7 = p6->parent) != 0) ?
                 (((p8 = p7->parent) != 0) ? &p8->pos : &p7->pos)
                 : &p6->pos)
                : &p5->pos)
               : &p4->pos)
              : &p3->pos)
             : &p2->pos)
            : &p1->pos)
           : &m->pos;
}

/* Hits every moby in a cone in front of a weapon and pushes it away; the push is read before it is set, as on the
 * disc: only its w is left. How the small steps are split into helpers is a guess that gives the disc's code. */
void shock_cannon_hit_cone(Moby *moby, DamageRecord *source) {
    Vars *vars = moby->vars;
    vu0_q point;
    s32 count, i;

    point = vu0_add_xyz(vars->pos, vu0_scale_xyz(vars->dir, vu0_lit_x(2.0f)));
    count = coll_test_sphere(&point, 129, moby, 0, 2.0f);
    if (count != 0) {
        Player *player = vars->player;
        f32 force = (alpha_mod_installed_count(player->inventory, 3, 4) * damage_bonus_per_mod + 1.0f) * 0.5f;

        for (i = 0; i < count; i++) {
            Moby *target = sphere_hit_mobys[i];
            DamageRecord hit;
            vu0_q way;
            f32 angle;

            if (target == moby) {
                continue;
            }
            way = vu0_sub_xyz(target->pos, vars->pos);
            vu0_normalize(&way);
            {
                f32 along;

                dot_to(&along, way, vars->dir);
                if (along < 0.65f) {
                    continue;
                }
            }
            hit.source_moby = source->source_moby;
            hit.flags = source->flags | 0x80000;
            hit.amount = source->amount;
            hit.f20 = source->f20;
            hit.source_class = source->source_class;
            hit.f28 = source->f28;
            hit.f18 = 3;
            hit.f19 = 2;
            if (multiplayer_match_mode == 1) {
                Moby *root = root_of(moby);

                angle = angle_distance(root->heading, math_atan2(vu0_lane_x(target->pos) - vu0_lane_x(*root_place(moby)), vu0_lane_y(target->pos) - vu0_lane_y(*root_place(moby))));
                hit.amount = weapon_get_distance_damage(player, 3, 20.0f, length(vu0_sub_xyz(moby->pos, sphere_hit_mobys[i]->pos)), angle);
            } else {
                hit.amount += hit.amount;
            }
            angle_between(&angle, &target->pos, &vars->pos);
            {
                f32 lanes[2];
                s32 vf15;

                vu0_sin_cos(angle, lanes, vf15);
                {
                    f32 x, y;

                    flat_push(&x, &y, lanes, force);
                    hit.push = vu0_set_xyz(hit.push, vu0_join(vu0_quad_floats(x, y), vu0_pair_const(0, 0)));
                }
            }
            ((f32 *)&hit.push)[2] = 1.0f;
            ((f32 *)&hit.push)[3] = 5627.9248f;
            if (hit.amount != 0.0f) {
                moby_damage_queue(target, &hit);
            }
        }
    }
}
