/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    vu0_q hang;
    vu0_q edge;
    u8 pad20[4];
    f32 yaw;
    s32 found;
    u8 pad2C[8];
    s32 flags;
    Moby *moby;
} Ledge;

typedef struct {
    u8 pad0[0x54];
    s32 (*f54)(Hero *);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *calls;
    u8 pad18[0x20 - 0x18];
    vu0_q basis[4];
    u8 pad60[0x130 - 0x60];
    vu0_q velocity;
    u8 pad140[0x204 - 0x140];
    f32 radius;
    u8 pad208[0x270 - 0x208];
    vu0_q down;
    u8 pad280[0x2CC - 0x280];
    f32 height_above_ground;
    u8 pad2D0[0x388 - 0x2D0];
    s16 ledge_grab_cooldown;
    u8 pad38A[0x658 - 0x38A];
    f32 anim_frame;
    u8 pad65C[0x1D0E - 0x65C];
    u8 jump_falling;
    u8 pad1D0F[0x1DA0 - 0x1D0F];
    Ledge ledge;
    u8 pad1DE0[0x25C4 - 0x1DE0];
    f32 time_scale;
    u8 pad25C8[4];
    s32 state;
    u8 pad25D0[4];
    s32 state_type;
    u8 pad25D8[0x266D - 0x25D8];
    u8 remote;
    u8 pad266E[0x2EF0 - 0x266E];
    Moby *moby;
};

typedef struct {
    u8 pad0[0x10];
    s32 flags;
} Health;

typedef struct {
    u8 pad0[0x3C];
    s32 flags;
} Collision;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
} Hit;

extern f32 seconds_per_frame;
extern Hit coll_hit;
extern vu0_q coll_hit_point[];
extern vu0_q coll_hit_normal[];

extern f32 hero_get_point_height(Hero *, vu0_q *);
extern void hero_set_point_height(Hero *, vu0_q *, vu0_q *, f32);
extern f32 hero_get_slope_angle(Hero *, vu0_q *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, void *);
extern s32 collision_hit_material(void);
extern s32 coll_sphere_push(vu0_q *, s32, Moby *, f32);
extern Health *moby_get_damage_vars(Moby *);
extern Collision *moby_pvar_header_word08(Moby *);
extern f32 math_cos(f32);
extern f32 math_atan2(f32, f32);

/* v scaled by a factor. */
static __inline__ vu0_q scaled(vu0_q v, f32 factor) {
    return vu0_scale_xyz(v, vu0_float_x(factor));
}

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Gives a vector another z. */
static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* The up axis of a matrix. */
static __inline__ vu0_q up_of(const vu0_q *m) {
    return m[2];
}

/* v turned and moved by a matrix. */
static __inline__ void place(vu0_q *out, vu0_q v, const vu0_q *m) {
    *out = vu0_turn4(v, m);
}

/* origin plus the offset v, given in the space of the matrix m. */
static __inline__ vu0_q placed(vu0_q origin, vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    place(r, v, m);
    return vu0_add_xyz(origin, r[0]);
}

/* a * b over x, y and z. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* Whether a is less than b. */
static __inline__ s64 is_less(f32 a, f32 b) {
    s64 r = 1;

    if (!(a < b)) {
        r = 0;
    }
    return r;
}

/* Looks for a ledge that the hero can grab in front of pos: probes down for a flat top, checks its height, finds the wall
 * below it, then slides along until there is room. Returns 1 and fills out with the hang point, the edge and the yaw. */
s32 hero_find_ledge(Hero *hero, vu0_q *pos, void *arg2, Ledge *out) {
    vu0_q top;
    vu0_q bottom;
    vu0_q to_ledge;
    vu0_q above;
    vu0_q from;
    vu0_q to;
    vu0_q normal;
    vu0_q line_from;
    vu0_q line_to;
    vu0_q start, step, spot, ledge, point, rise, side, lift, across, up, flat, away;
    s32 can_grab;
    s32 i, j;
    s32 hit, found;
    u8 count;
    f32 drop, forward, reach_up, reach_down, hang, least, wall;
    f32 height, part;

    if (out != 0 && hero->state != 0x17) {
        out->found = 0;
    }
    if (hero->ledge_grab_cooldown != 0) {
        return 0;
    }
    can_grab = 0;
    if ((hero->state_type == 4 && (hero->jump_falling != 0 || hero_get_point_height(hero, &hero->velocity) < seconds_per_frame * 0.5f * hero->time_scale)) ||
        hero->state_type == 2 || hero->state == 8 || hero->state == 0x19 || hero->state == 0x1A) {
        can_grab = 1;
    }
    if (hero->state == 0xE && hero->anim_frame < 24.0f) {
        can_grab = 0;
    }
    if (out != &hero->ledge) {
        can_grab = 1;
    }
    if (can_grab) {
        if (hero->remote != 0 || hero->state_type == 4) {
            drop = -0.7f;
            forward = 0.3f;
            reach_up = 1.5f;
            reach_down = 1.15f;
            hang = -1.43f;
            least = 1.8f;
            wall = 0.5f;
            count = 1;
        } else {
            drop = -0.7f;
            forward = 0.3f;
            reach_up = 2.25f;
            reach_down = 1.9f;
            hang = -1.43f;
            least = 1.8f;
            wall = 0.5f;
            count = 4;
        }
        start = vu0_add_xyz(*pos, scaled(hero->basis[0], hero->radius + forward));
        top = vu0_add_xyz(start, scaled(up_of(hero->basis), reach_up + 0.15f));
        bottom = vu0_add_xyz(start, scaled(up_of(hero->basis), -reach_down));
        hit = 0;
        step = vu0_scale_xyz(hero->basis[0], vu0_const_x(0x3E99999A));
        for (i = 0; i < count; i++) {
            top = vu0_add_xyz(top, step);
            bottom = vu0_add_xyz(bottom, step);
            if (coll_test_line(&top, &bottom, 4, hero->moby, 0) != 0) {
                s32 material = collision_hit_material();

                if (material != 9 && material != 12 && material != 0 && hero_get_slope_angle(hero, coll_hit_normal) < 0.34906584f) {
                    hit = 1;
                }
            }
            if (hit) {
                break;
            }
        }
        if (hit) {
            if (coll_hit.moby != 0) {
                s32 ok = 0;
                Health *health = moby_get_damage_vars(coll_hit.moby);
                Collision *collision = moby_pvar_header_word08(coll_hit.moby);

                if (health != 0 && (health->flags & 1)) {
                    ok = 1;
                } else if (collision != 0) {
                    ok = collision->flags & 1;
                }
                if (!ok) {
                    return 0;
                }
            }
            if (out != 0) {
                out->moby = coll_hit.moby;
            }
            ledge = coll_hit_point[0];
            to_ledge = vu0_sub_xyz(ledge, *pos);
            spot = coll_hit_point[0];
            if (reach_up < hero_get_point_height(hero, &to_ledge)) {
                return 0;
            }
            up = up_of(hero->basis);
            part = vu0_lane_z_plain(ledge);
            if (out != 0) {
                above = vu0_add_xyz(ledge, vu0_scale_xyz(up, vu0_const_x(0x3F19999A)));
                if (coll_sphere_push(&above, 4, hero->moby, 0.45f) != 0) {
                    out->flags |= 1;
                } else {
                    out->flags &= ~1;
                }
            }
            set_vec(&ledge, &spot);
            set_z(&ledge, part);
            height = hero_get_point_height(hero, &to_ledge);
            if (height + hero->height_above_ground < least) {
                return 0;
            }
            if (height < 0.5f) {
                return 0;
            }
            set_vec(&point, &ledge);
            flat = vu0_pair_const_q(0x3F800000, 0);
            to = vu0_join(flat, vu0_pair_mixed(drop, 0));
            to = placed(ledge, to, hero->basis);
            from = vu0_sub_xyz(*pos, to);
            hero_set_point_height(hero, &from, &from, 0.0f);
            from = vu0_add_xyz(from, to);
            found = 0;
            rise = up_of(hero->basis);
            rise = scaled(rise, -drop / 5.0f);
            for (j = 0; j < 5; j++) {
                if (coll_test_line(&from, &to, 2, 0, 0) != 0) {
                    normal = coll_hit_normal[0];
                    vu0_normalize(&normal);
                    hero_set_point_height(hero, &normal, &normal, 0.0f);
                    found = 1;
                    break;
                }
                from = vu0_add_xyz(from, rise);
                to = vu0_add_xyz(to, rise);
            }
            if (!found) {
                return 0;
            }
            part = dot(hero->basis[0], normal);
            if (!(is_less(part, math_cos(1.134464f)) & 0xFF)) {
                return 0;
            }
            side = vu0_resize_copy(hero->down, -0.05f);
            across = vu0_resize_copy(normal, 0.03f);
            set_vec(&lift, &across);
            lift = vu0_add_xyz(lift, side);
            across = vu0_add_xyz(across, side);
            line_to = vu0_add_xyz(point, across);
            line_from = vu0_add_xyz(point, lift);
            j = 0;
            do {
                if (coll_test_line(&line_from, &line_to, 4, hero->moby, 0) == 0) {
                    if (out != 0) {
                        out->edge = ledge;
                        away = vu0_resize_copy(normal, wall);
                        set_vec(&rise, &away);
                        out->hang = vu0_resize_copy(hero->down, -hang);
                        out->hang = vu0_add_xyz(out->hang, rise);
                        out->hang = vu0_add_xyz(out->edge, out->hang);
                        out->yaw = math_atan2(vec_x(normal), vec_y(normal));
                        if (hero->remote != 0 || hero->calls->f54(hero) != 0) {
                            out->found = 1;
                        }
                    }
                    return 1;
                }
                j++;
                ledge = coll_hit_point[0];
                line_from = vu0_add_xyz(ledge, lift);
                line_to = vu0_add_xyz(ledge, across);
            } while ((f32)j < 2.4f / 0.03f);
        }
    }
    return 0;
}
