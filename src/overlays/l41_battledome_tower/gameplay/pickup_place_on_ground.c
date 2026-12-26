/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct Vars {
    u8 pad00[0xEC];
    s32 weapon_id;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct CollisionHit {
    u8 pad00[0x18];
    s32 moby;
    u8 pad1C[4];
    vu0_q point;
    u8 pad30[0x40 - 0x30];
    vu0_q normal;
} CollisionHit;

extern CollisionHit collision_hit;
extern s32 pickup_is_health(void *);
extern s32 pickup_class_to_weapon_id(s16);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern s32 coll_sphere_push(vu0_q *, s32, void *, f32);
extern s32 collision_hit_material(void);
extern f32 math_atan2(f32, f32);
extern void moby_update_bounds(void *);

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}


static __inline__ f32 length_xy(const vu0_q *v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(*v, *v)), saved);
    return vu0_read_x(root);
}

static __inline__ f32 angle_xy(const vu0_q *v) {
    return math_atan2(vec_x(*v), vec_y(*v));
}

static __inline__ f32 angle_up(const vu0_q *v) {
    return math_atan2(vec_z(*v), length_xy(v));
}

static __inline__ vu0_q up_scaled(const vu0_q *axes, f32 length) {
    return vu0_resize_copy(axes[2], length);
}

/* Sets a pickup on the ground below it. For the health pickup it also leans it to the slope of
   the ground there. Stores the weapon the pickup gives in its pvars. */
void pickup_place_on_ground(Moby *moby) {
    Vars *vars = moby->vars;

    if (pickup_is_health(moby) == 0) {
        vu0_q from;
        vu0_q to;

        from = up_scaled(moby->basis, 0.5f);
        from = vu0_add_xyz(from, moby->position);
        to = up_scaled(moby->basis, -20.0f);
        to = vu0_add_xyz(to, moby->position);
        if (coll_test_line(&from, &to, 0x22, 0, 0) && collision_hit.moby == 0) {
            moby->position = collision_hit.point;
        }
    } else if (coll_sphere_push(&moby->position, 0x1026, moby, 2.0f) && collision_hit_material() == 2) {
        moby->angle[1] = angle_up(&collision_hit.normal);
        moby->angle[2] = angle_xy(&collision_hit.normal);
        euler_basis(moby, moby->angle);
        moby->position = collision_hit.point;
        moby_update_bounds(moby);
    }
    vars->weapon_id = pickup_class_to_weapon_id(moby->class_id);
}
