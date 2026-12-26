/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q velocity;
    s32 mode;
    s32 timer;
    f32 minZ;
    f32 gravity;
} FallVars;

typedef struct {
    u8 type;
    u8 blend;
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    FallVars fall;
} Particle;

extern struct { u8 *p; } D_0021EAC0;
extern vu0_q coll_hit_point[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern s32 collision_hit_material(void);
extern f32 water_surface_height(vu0_q, s32);
extern void particle_spawn_drifting_puff(vu0_q *, f32, u8 *, s32, f32);
extern void particle_spawn_level_puff(vu0_q *, s32, f32, f32);
extern void particle_free(Particle *);

static __inline__ vu0_q addVelocity(vu0_q velocity, vu0_q position) {
    return vu0_add_xyz(position, velocity);
}

static __inline__ s32 isLess(f32 a, f32 b) {
    s32 r = 1;
    if (!(a < b)) {
        r = 0;
    }
    return (u8)r;
}

/* Update of a falling particle: it flies freely, ends where its path hits the world, or settles on a surface below it;
 * gravity pulls it down and, once its time is up or it is below its floor, it fades out and is freed. */
void particle_update_falling_debris(Particle *p) {
    FallVars *vars = &p->fall;
    vu0_q next;
    f32 surface_z;

    if (vars->mode == 0) {
        p->position = vu0_add_xyz(p->position, vars->velocity);
    } else if (vars->mode == 1) {
        next = addVelocity(vars->velocity, p->position);
        if (coll_test_line(&p->position, &next, 2, 0, 0) != 0) {
            if (collision_hit_material() == 0) {
                particle_spawn_drifting_puff(coll_hit_point, 0.2f, D_0021EAC0.p, -1, 5250.0f);
            }
            particle_free(p);
            return;
        }
        p->position = next;
    } else if (vars->mode == 3) {
        p->position = addVelocity(vars->velocity, p->position);
        surface_z = water_surface_height(p->position, 0);
        if (isLess(vec_z(p->position), surface_z)) {
            p->position = vu0_set_z(p->position, vu0_float_x(surface_z));
            particle_spawn_drifting_puff(&p->position, 0.2f, D_0021EAC0.p, -1, 5250.0f);
            particle_free(p);
            return;
        }
    } else {
        vu0_q next_position;
        next_position = addVelocity(vars->velocity, p->position);
        if (coll_test_line(&p->position, &next_position, 2, 0, 0) != 0) {
            if (collision_hit_material() != 0) {
                coll_hit_point[0] = vu0_add_z(coll_hit_point[0], vu0_const_x(0x3D4CCCCD));
                particle_spawn_level_puff(coll_hit_point, -1, 0.25f, 3150.0f);
            }
            particle_free(p);
            return;
        }
        p->position = next_position;
    }
    vars->velocity = vu0_sub_z(vars->velocity, vu0_load_x(vars->gravity));
    p->angle += 2;
    if (--vars->timer <= 0 || isLess(vu0_lane_z(p->position), vars->minZ)) {
        p->color += 0xF0000000;
        if (p->color < 0) {
            particle_free(p);
        }
    }
}
