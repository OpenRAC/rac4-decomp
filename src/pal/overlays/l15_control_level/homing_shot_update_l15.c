/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf13 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q target;
    f32 yaw;
    f32 pitch;
    f32 floor;
    f32 ceiling;
    s32 life;
    u8 pad24[0x10];
    f32 yaw_goal;
    f32 spin;
    f32 scale;
    u8 pad40[0x10];
    vu0_q trail[4];
} HomingShotVars;

typedef struct Moby Moby;
struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x49];
    u16 age;
    u8 pad6C[0x40];
    HomingShotVars *vars;
    u8 padB0[8];
    Moby *parent;
    s16 class_id;
};

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    s32 unk1C;
    vu0_q position;
} Hit;

extern s32 draw_callbacks[2];
extern s32 D_002225A0[2];
extern s32 zero_vector[2];
extern s32 D_00223450[2];
extern Hit collision_hit;
extern vu0_q D_0023FFE0;

extern s32 explosion_spawn(vu0_q, f32, f32, f32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern s32 ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern void moby_delete_pal(void *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void func_00474368(void *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 func_00476080(f32 *, f32, f32);
extern s32 sound_play_class_at(s32, s32, void *, void *, s32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern void effect_spawn_impact_burst(void *, vu0_q, vu0_q, f32, s32, s32, s32, s32);
extern void effect_spawn_spark_burst(void *, vu0_q, vu0_q, s32, f32, f32, f32, s32, s32, s32, s32);
extern void homing_shot_draw(void *);

/* The distance between two points on the ground. */
static __inline__ f32 ground_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* v scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The vector of a length at an angle on the ground. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    f32 x, y;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    x = pair[0] * length;
    y = pair[1] * length;
    return vu0_join(vu0_quad_floats(y, x), vu0_pair_const_q(0, 0));
}

/* A number kept between -limit and limit. */
static __inline__ f32 within(f32 x, f32 limit) {
    x = x > limit ? limit : x;
    return x < -limit ? -limit : x;
}

/* How near a distance is within a range: 1 at the point, 0 from the range on. */
static __inline__ f32 share_of(f32 x, f32 range) {
    x = 1.0f - x / range;
    return x < 0.0f ? 0.0f : x;
}

/* A number kept between 0 and 1. */
static __inline__ f32 unit_share(f32 x) {
    x = x > 1.0f ? 1.0f : x;
    return x < 0.0f ? 0.0f : x;
}

/* The object at the top of a chain of parents. */
static __inline__ Moby *top_of(Moby *a) {
    Moby *b, *c, *d, *e, *f, *g, *h, *i;

    return !(b = a->parent) ? a
         : !(c = b->parent) ? b
         : !(d = c->parent) ? c
         : !(e = d->parent) ? d
         : !(f = e->parent) ? e
         : !(g = f->parent) ? f
         : !(h = g->parent) ? g
         : !(i = h->parent) ? h : i;
}

/* Whether the last hit was a live object of one of the two shielded classes. */
static __inline__ s32 hit_shield(Hit *hit) {
    Moby *moby = hit->moby;
    s32 valid = 0;

    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && (moby->class_id == 0x186D || moby->class_id == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Looks for a hit between two points; a shield that is up is told. */
static __inline__ s32 find_hit(vu0_q *from, vu0_q *to, s32 flags, void *skip, void *damage) {
    s32 hit;

    player_mobys_restore_collision_except(-1);
    hit = coll_test_line(from, to, flags, skip, damage);
    if (hit) {
        if (hit_shield(&collision_hit)) {
            Moby *shield = collision_hit.moby;

            if ((u8)(shield->state ^ 3) == 0) {
                func_00474368(shield, 4, -1);
            }
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Turns a homing shot towards its target between its floor and its ceiling, moves it and bursts it when it hits something.
 * end is read before it is set, as on the disc: only its w is left. */
void homing_shot_update_l15(Moby *moby) {
    HomingShotVars *pvars = moby->vars;

    if (moby->state == 0) {
        vu0_q next;
        vu0_q offset;
        vu0_q way;
        vu0_q step;
        f32 floor_limit;
        f32 ceiling_limit;
        f32 near;
        f32 yaw;
        f32 distance;
        f32 facing;
        f32 speed;
        f32 rate;
        s32 left;
        s32 stop;

        pvars->trail[3] = pvars->trail[2];
        pvars->trail[2] = pvars->trail[1];
        pvars->trail[1] = pvars->trail[0];
        pvars->trail[0] = moby->position;
        func_00476080(&pvars->yaw, pvars->yaw_goal, 0.03141593f);
        func_00476080(&pvars->pitch, 1.5707964f, 0.03141593f);
        floor_limit = unit_share(1.0f - (vu0_lane_z(moby->position) - pvars->floor));
        if (floor_limit != 0.0f) {
            floor_limit = (1.0f - floor_limit) * -1.5707964f;
            pvars->pitch = pvars->pitch < floor_limit ? floor_limit : pvars->pitch;
        }
        ceiling_limit = unit_share(1.0f - (pvars->ceiling - vu0_lane_z(moby->position)));
        if (ceiling_limit != 0.0f) {
            ceiling_limit = (1.0f - ceiling_limit) * 1.5707964f;
            pvars->pitch = pvars->pitch > ceiling_limit ? ceiling_limit : pvars->pitch;
        }
        near = share_of(ground_distance(moby->position, pvars->target), 10.0f);
        if (near != 0.0f) {
            pvars->pitch = within(pvars->pitch, (1.0f - near) * 1.5707964f);
        }
        {
            vu0_q a = pvars->target;
            vu0_q b = moby->position;

            yaw = angle_add_pal(pvars->yaw, math_atan2_pal(vec_x(a) - vec_x(b), vec_y(a) - vec_y(b)));
        }
        distance = ground_distance(moby->position, pvars->target);
        way = vector_from_angles_pal(D_00223450, 1.0f, yaw,
                            angle_add_pal(pvars->pitch, math_atan2_pal(distance, vu0_lane_z(pvars->target) - vu0_lane_z(moby->position))));
        offset = vu0_sub_xyz(pvars->target, moby->position);
        distance = length_of(offset);
        offset = unit_of(offset);
        facing = dot(offset, way);
        facing = facing < 0.1f ? 0.1f : facing;
        left = pvars->life - moby->age;
        if (left <= 0) {
            left = 1;
        }
        rate = 1.0f / (f32)left;
        speed = distance * rate / facing;
        speed = speed > 0.40000004f ? 0.40000004f : speed;
        step = vu0_resize_own_ones(&way, speed);
        next = vu0_add_xyz(moby->position, step);
        stop = 0;
        if (find_hit(&moby->position, &next, 0, moby, 0)) {
            Moby *other = collision_hit.moby;

            if (other == 0 || top_of(other)->class_id != 0x2606) {
                stop = 1;
            }
        }
        moby->position = next;
        effect_spawn_spark_burst(D_002225A0, next, vu0_zero_q(), 2, 0.5f, 0.0f, 0.004f, 0, 0, color_mix_pal(0xFFC04020, 0xFF802010, rand_range_pal(0.0f, 1.0f)), 0);
        moby->age++;
        {
            f32 part = (f32)moby->age / (f32)pvars->life;

            pvars->spin = angle_add_pal(pvars->spin, (part + 1.0f) * 0.12566371f);
        }
        if (!stop && length_of(vu0_sub_xyz(moby->position, pvars->target)) >= 0.333f) {
            callback_list_append_pal(draw_callbacks, homing_shot_draw, moby);
            return;
        }
        explosion_spawn(moby->position, 0.75f, 1.0f, pvars->scale, 1, 0x19, 0x14, 0x14, 1.5f, 0, 0x14, 2, 1, 1, 1, 0, 0, 0, 0xA0801,
                      0, 0x40604020, 0x80000080, 0x50505050, 0xFFFF0000, -1, 0xFFFF0000, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                      *(vu0_q *)zero_vector);
        sound_play_class_at(0x1E, 0, moby, 0, 0x260B);
        {
            s32 i;
            vu0_q end;

            for (i = 0; i < 2; i++) {
                f32 radius = rand_range_pal(4.0f, 8.0f);
                f32 angle = rand_angle_pal();
                f32 height;

                end = vu0_set_xyz(end, at_angle(angle, radius));
                end = vu0_add_xyz(end, moby->position);
                height = collision_ground_height(end, 0, 0, 0.5f, 32.0f);
                if (height != 0.0f) {
                    end = vu0_set_z(end, vu0_float_x(height));
                }
                ribbon_moby_request_spawn(D_002225A0, &moby->position, &end, (rand_int_pal(0xA, 0x1E) * 5 + 2) / 6, 4, 0, 0, 0, 0, 0x7F7F2000);
                effect_spawn_impact_burst(D_002225A0, moby->position, D_0023FFE0, 1.0f, 0x7F808080, 0x808080, 1, 1);
            }
        }
        moby_delete_pal(moby);
    }
}
