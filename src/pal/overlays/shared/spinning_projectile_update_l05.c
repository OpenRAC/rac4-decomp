/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    vu0_q velocity;
    Moby *target;
    f32 damage;
    u8 pad18[0xC];
    s32 frames;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[0xC];
    u16 class_id;
    u8 padBE[2];
    vu0_q axes[3];
};

typedef struct {
    u8 pad0[0x1A];
    u16 source_class;
    u8 pad1C[0x14];
} DamageRecord;

f32 spinning_projectile_spin_degrees = 10.0f;
u32 spinning_projectile_glow_color_l05 = 0x80103080;
u32 spinning_projectile_core_color_l05 = 0xffffffff;
extern s32 draw_callbacks[2];
extern s32 zero_vector[2];
extern Moby *coll_hit_moby_l05[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern s32 coll_sphere_push(vu0_q *, s32, void *, f32);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void moby_delete_pal(void *);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(void *, s32, s32);
extern void damage_record_init_pal(void *, void *, s32, f32, vu0_q);
extern void moby_damage_sphere(void *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void particle_spawn_flat_ring(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern void projectile_draw_glow_l05(void *);

/* A vector scaled to length 1, with the place of the result known before the copy. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *unit = &r;

    r = v;
    vu0_normalize(unit);
    return r;
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);
    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;
    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

/* Flies a projectile by its velocity, spinning, and explodes it when it hits something or after 240 frames;
 * in state 1 it leaves sparkles and goes. */
void spinning_projectile_update_l05(Moby *moby) {
    Vars *vars = moby->vars;

    vars->frames++;
    if (vars->frames > 240) {
        moby_damage_sphere(moby, moby->position, 0x801, 0, 0.6f, vars->damage, 0.0f, 1, 0);
        func_00474368(moby, 1, -1);
    }
    switch (moby->state) {
    case 0: {
        Vector next;
        DamageRecord record;

        next.q = vu0_add_xyz(moby->position, vars->velocity);
        damage_record_init_pal(&record, moby, 1, vars->damage, vars->velocity);
        record.source_class = moby->class_id;
        if (coll_test_line(&moby->position, &next.q, 0, moby, &record) || coll_sphere_push(&moby->position, 0, moby, 0.3f)) {
            if (coll_hit_moby_l05[0] == 0 || coll_hit_moby_l05[0] != vars->target) {
                moby_damage_sphere(moby, moby->position, 0x801, 0, 0.6f, vars->damage, 0.0f, 1, 0);
                func_00474368(moby, 1, -1);
                return;
            }
        }
        moby->position = next.q;
        break;
    }
    case 1: {
        f32 size = rand_range_pal(8.0f, 10.0f);

        particle_spawn_flat_ring(&moby->position, 12, size * 0.3f, size, spinning_projectile_glow_color_l05, 0, 10, *(vu0_q *)zero_vector, 0.0f, 0);
        particle_spawn_flat_ring(&moby->position, 12, size * 0.04f, size * 0.4f, spinning_projectile_core_color_l05, 1, -10, *(vu0_q *)zero_vector, 0.0f, 0);
        moby_delete_pal(moby);
        return;
    }
    }
    turn_about(&moby->axes[2], moby->axes[2], moby->axes[1], spinning_projectile_spin_degrees * 0.017453292f);
    turn_about(&moby->axes[0], moby->axes[0], moby->axes[1], spinning_projectile_spin_degrees * 0.017453292f);
    callback_list_append_pal(draw_callbacks, projectile_draw_glow_l05, moby);
}
