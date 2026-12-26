/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0000[0x20];
    vu0_q basis[4];
    u8 pad0060[0xA0 - 0x60];
    vu0_q position;
    u8 pad00B0[0x204 - 0xB0];
    f32 radius;
    u8 pad0208[0x218 - 0x208];
    f32 wall_distance;
    u8 pad021C[4];
    f32 wall_slope;
    u8 wall_is_enemy_moby;
    u8 wall_is_moby;
    u8 pad0226[2];
    f32 drop_depth;
    f32 f22C;
    s32 drop_found;
    u8 pad0234[0x2F0 - 0x234];
    s32 f2F0;
    u8 pad02F4[0x2672 - 0x2F4];
    u8 probes_disabled;
    u8 pad2673[0x2EF0 - 0x2673];
    void *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 player_index;
} Hero;

typedef struct {
    u8 pad00[0x18];
    void *moby;
    u8 pad1C[4];
    u8 pad20[0x30];
} CollisionHit;

extern void hero_move_by_speed(Hero *);
extern s32 hero_check_obstacle_ahead(Hero *, f32 *, f32, f32);
extern f32 math_atan2(f32, f32);
extern s32 moby_is_crate(void *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 coll_sphere_push(vu0_q *, s32, s32, f32);
extern s32 game_frame_count;
extern CollisionHit collision_hit;
extern vu0_q coll_hit_point[];
extern vu0_q coll_hit_normal[];

/* The length of a vector's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The distance between two points. */
static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(*a, *b);
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(d, d), vu0_ones(), acc), saved));
}

/* Places a point given in the hero's own axes. */
static __inline__ void place_point(const Hero *hero, const vu0_q *basis, vu0_q *out, vu0_q offset) {
    vu0_q turned[1];

    *out = offset;
    *out = turned[0] = vu0_turn4(*out, basis);
    *out = vu0_add_xyz(*out, hero->position);
}

/* Looks at the surroundings in front of the hero. In every third frame it looks for a wall within 4 units and keeps
 * its distance, its slope and whether it is an object; in every fifth frame it looks for a drop of more than 3 units
 * with room to reach over the edge, and keeps its depth. */
void hero_probe_surroundings(Hero *hero) {
    vu0_q top, bottom, probe, forward;
    f32 depth, offset;
    s32 hit;

    if (hero->probes_disabled != 0) {
        return;
    }
    hero_move_by_speed(hero);
    if ((game_frame_count + hero->player_index) % 3 == 0) {
        hero->wall_distance = 4.0f;
        hero->wall_is_enemy_moby = 0;
        hero->wall_is_moby = 0;
        if (hero_check_obstacle_ahead(hero, &hero->wall_distance, 0.7f, 4.0f)) {
            hero->wall_slope = math_atan2(vec_z(coll_hit_normal[0]), length_xy(coll_hit_normal[0]));
            if (collision_hit.moby != 0) {
                hero->wall_is_moby = 1;
                if (moby_is_crate(collision_hit.moby)) {
                    hero->wall_is_enemy_moby = 1;
                }
            }
        }
    }
    if ((game_frame_count + hero->player_index) % 5 == 0) {
        hero->drop_found = 0;
        hero->drop_depth = 0.0f;
        if (hero->f2F0 == 0) {
            return;
        }
        forward = vu0_pair_const_q(0x3F8CCCCD, 0);
        place_point(hero, hero->basis, &top, vu0_join(forward, vu0_pair_const_q(0x3F800000, 0)));
        place_point(hero, hero->basis, &bottom, vu0_join(forward, vu0_pair_const_q(0xC1A00000, 0)));
        bottom = vu0_max_z(bottom, vu0_const_x(0x3F000000));
        depth = 20.0f;
        hit = coll_test_line(&top, &bottom, 2, hero->moby, 0);
        if (hit) {
            depth = distance(&top, coll_hit_point);
        }
        if (!hit || depth > 3.0f) {
            offset = -0.4f;
            do {
                place_point(hero, hero->basis, &probe, vu0_join(vu0_pair_mixed(offset + 1.1f, 0.0f), vu0_pair_const_q(0, 0)));
                if (!coll_sphere_push(&probe, 2, 0, hero->radius)) {
                    hero->drop_found = 1;
                    if (!hit) {
                        hero->drop_depth = 20.0f;
                    } else {
                        hero->drop_depth = depth;
                    }
                    hero->f22C = hero->radius + offset > 0.0f ? hero->radius + offset : 0.0f;
                    return;
                }
                offset += 0.1f;
            } while (offset < 0.5f);
        }
    }
}
