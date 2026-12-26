/* cflags: -ffast-math -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    vu0_q r[3];
} Matrix;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xB8 - 0x21];
    struct MobyClassView *parent;
    u8 padBC[0xC0 - 0xBC];
    Matrix mtx;
} Moby;

struct MobyClassView {
    u8 pad0[0xBC];
    s16 class_id;
};

typedef struct { vu0_q q; } Quad;
typedef struct { u8 b; } Flag;

typedef struct WalkerVars WalkerVars;

typedef struct {
    u8 pad0[0x40];
    vu0_q *(*get)(struct MobyClassView *);
} Vt;

struct WalkerVars {
    u8 pad0[0x14];
    f32 body_z;
    f32 f18;
    u8 pad1C[0x30 - 0x1C];
    f32 max_speed;
    u8 pad34[0x3A - 0x34];
    u8 sound_timer;
    u8 pad3B;
    f32 f3C;
    u8 pad40[0x4C - 0x40];
    Vt *vt;
    s32 stepping_leg[2];     /* 0x50 */
    s32 step_frames[2];      /* 0x58 */
    f32 lift_z[2];           /* 0x60 */
    f32 vertical_speed[2];   /* 0x68 */
    f32 horizontal_speed[2]; /* 0x70 */
    s32 target_surface[2];   /* 0x78 */
    Vec step_point[2];       /* 0x80 */
    Vec step_target[2];      /* 0xA0 */
    u8 padC0[0xC8 - 0xC0];
    s16 surface[4];    /* 0xC8 */
    u8 padD0[0x230 - 0xD0];
    Vec rest_offsets[4]; /* 0x230 */
    Vec feet[4];         /* 0x270 */
    u8 grounded[4];      /* 0x2B0 */
    f32 ground[4];       /* 0x2B4 */
    s8 owner[4];         /* 0x2C4 */
    u8 pad2C8[0x2D8 - 0x2C8];
    f32 impact[4];       /* 0x2D8 */
    u8 pad2E8[0x3F8 - 0x2E8];
    f32 turn_rate;
};

extern s32 game_frame_count;
extern u8 *moby_array;
extern s32 walker_leg_pairs[][2];
extern s32 timer_tick_byte(void *);
extern s32 timer_tick_pal(void *);
extern s32 rand_int_pal(s32, s32);
extern f32 lerp_float_pal(f32, f32, f32);
extern void math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern void math_velocity_approach_accel(f32 *, f32, f32, f32, f32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void matrix_make_rotation_z(Matrix *, f32);
extern f32 walker_get_ride_margin(void *, void *);
extern f32 walker_ground_height(vu0_q, s32 *, f32);
extern s32 walker_foot_above_deep_surface(void *, s32, s32 *);
extern void walker_clip_foot_target(Moby *, WalkerVars *, vu0_q *);
extern void walker_foot_land_effects(Moby *, WalkerVars *, s32, s32);
extern void walker_spawn_skid_dust(Moby *, WalkerVars *, s32);

/* A vector of an array as a quadword, by address. */
static __inline__ vu0_q *at(Vec *v) {
    return (vu0_q *)v;
}

static __inline__ vu0_q nil(void) {
    return vu0_const_x(0);
}

/* The vector without its height. */
static __inline__ vu0_q flat(vu0_q v) {
    return vu0_set_z(v, nil());
}

/* The length of the vector on the ground plane. */
static __inline__ f32 lengthXY(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ f32 lengthSquaredXY(vu0_q v) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(sum[0]);
}

static __inline__ f32 dotXYZ(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), &sum[0]);
    return vu0_read_x(sum[0]);
}

/* The same with the ones made inside the sum. */
static __inline__ f32 dotXYZ1(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_own_ones(vu0_mul(a, b));
    return vu0_read_x(saved[0]);
}

static __inline__ s32 isLessInt(s32 a, s32 b) {
    return a < b;
}

static __inline__ s32 isMore(f32 a, f32 b) {
    s32 more = b < a;

    return (u8)more;
}

static __inline__ s32 isLess(f32 a, f32 b) {
    s32 less = a < b;

    return (u8)less;
}

static __inline__ s32 isLessEq(f32 a, f32 b) {
    s32 less = a <= b;

    return (u8)less;
}

/* The kind of ground of a foot that stands on none. */
static __inline__ s16 noSurface(void) {
    return -1;
}

#define Q(v) (*(vu0_q *)&(v))

static __inline__ vu0_q get(const Vec *v) {
    return *(const vu0_q *)v;
}

/* The number of the moby in the table. */
static __inline__ s32 indexOf(Moby *moby) {
    return ((u8 *)moby - moby_array) >> 8;
}

/* Whether the side may step in this frame: the sides take turns. */
static __inline__ s32 isParity(s32 side) {
    s32 turn;

    if (game_frame_count % 2 == side) {
        turn = 1;
    } else {
        turn = 0;
    }
    return turn;
}

/* The same over four frames, each moby shifted by its number. */
static __inline__ s32 isTurn(Moby *moby, s32 side) {
    s32 turn;

    if ((game_frame_count + indexOf(moby)) % 4 == side * 2) {
        turn = 1;
    } else {
        turn = 0;
    }
    return turn;
}

/*
 * The steps of the vector arithmetic, each by value over a worker that takes addresses.
 */
static __inline__ void addTo(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_add_xyz(*a, *b);
}

static __inline__ vu0_q added(vu0_q a, vu0_q b) {
    vu0_q r;

    addTo(&r, &a, &b);
    return r;
}

static __inline__ void subTo(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_sub_xyz(*a, *b);
}

static __inline__ vu0_q apart(vu0_q a, vu0_q b) {
    vu0_q r;

    subTo(&r, &a, &b);
    return r;
}

static __inline__ void setZTo(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_set_z(*a, *b);
}

static __inline__ vu0_q withZ(vu0_q a, vu0_q b) {
    vu0_q r;

    setZTo(&r, &a, &b);
    return r;
}

static __inline__ void setWTo(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_set_w(*a, *b);
}

static __inline__ vu0_q withW(vu0_q a, vu0_q b) {
    vu0_q r;

    setWTo(&r, &a, &b);
    return r;
}

static __inline__ void addXYTo(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_add_xy(*a, *b);
}

static __inline__ vu0_q addedXY(vu0_q a, vu0_q b) {
    vu0_q r;

    addXYTo(&r, &a, &b);
    return r;
}

static __inline__ void turnTo(vu0_q *r, const vu0_q *a, const vu0_q *m) {
    *r = vu0_turn(*a, m);
}

static __inline__ vu0_q turned(vu0_q a, const vu0_q *m) {
    vu0_q r;

    turnTo(&r, &a, m);
    return r;
}

static __inline__ void squaredTo(f32 *r, const vu0_q *a) {
    *r = lengthSquaredXY(*a);
}

static __inline__ f32 squaredOf(vu0_q a) {
    f32 r;

    squaredTo(&r, &a);
    return r;
}

static __inline__ void flatTo(vu0_q *r, const vu0_q *a) {
    *r = flat(*a);
}

static __inline__ vu0_q flattened(vu0_q a) {
    vu0_q r;

    flatTo(&r, &a);
    return r;
}

/*
 * Moves the two feet of a walker between its four contact points and settles the legs on the ground: weighs how far each
 * point is from where it should stand, steps the feet that are under way, drops the points that carry no foot, and picks
 * the pair of points to lift next.
 */
void walker_update_legs(Moby *moby, WalkerVars *vars) {
    f32 weight[4];
    Matrix turn;
    s32 surf;
    s32 j;
    s32 best;
    Quad target;
    Quad foot;
    Quad step;
    Quad delta;
    Quad side;
    Quad other;
    vu0_q *velocity;
    vu0_q *m;
    Quad lead;
    s32 i;
    s32 k;
    s32 s;
    s32 stepping;
    f32 total_threshold;
    f32 urgent_weight;
    f32 partner_weight;
    f32 speed;
    f32 lag;
    f32 near_;
    f32 far_;
    f32 total;
    f32 most_weight;
    f32 swing_scale;
    f32 lift_scale;
    f32 d;

    velocity = vars->vt->get(moby->parent);
    timer_tick_byte(&vars->sound_timer);
    total_threshold = lerp_float_pal(150.0f, 1.0f, vars->f3C);
    urgent_weight = lerp_float_pal(350.0f, 15.0f, vars->f3C);
    partner_weight = lerp_float_pal(300.0f, 0.1f, vars->f3C);
    speed = ratio(lengthXY(*velocity), 0.120000005f);
    best = -1;
    speed = speed / vars->max_speed;
    speed = speed < 1.0f ? speed : 1.0f;
    lag = 1.0f - speed * 0.8f;
    far_ = lag * 2.1f;
    lead.q = vector_limit_length(flattened(vu0_scale_xyz(*velocity, vu0_const_x(0x41700000))), (1.0f - lag) * 2.1f);
    stepping = 0;
    m = moby->mtx.r;
    foot.q = lead.q;
    total = 0.0f;
    most_weight = 0.0f;
    d = lerp_float_pal(70.0f, 50.0f, vars->f3C);
    matrix_make_rotation_z(&turn, d * vars->turn_rate);
    near_ = lag * 0.6f;

    for (i = 0; i < 4; i++) {
        if (vars->owner[i] >= 0) {
            stepping = 1;
        } else {
            f32 far;
            s32 acc;

            target.q = Q(vars->rest_offsets[i]);
            target.q = vu0_sub_z(target.q, vu0_load_x(vars->f18));
            target.q = vu0_turn4_row(target.q, moby->mtx.r[0], m[1], m[2], vu0_unit_r(), acc);
            side.q = target.q;
            target.q = added(target.q, added(moby->pos, lead.q));
            far = lengthXY(apart(target.q, Q(vars->feet[i])));
            if (far < near_) {
                weight[i] = 0.0f;
            } else {
                weight[i] = (far - near_) / (far_ - near_) * 100.0f;
                other.q = added(turned(side.q, turn.r), added(moby->pos, lead.q));
                far = lengthXY(apart(other.q, Q(vars->feet[i])));
                if (far < near_) {
                    target.q = other.q;
                    weight[i] = 0.0f;
                } else {
                    far = (far - near_) / (far_ - near_) * 100.0f;
                    if (weight[i] < far) {
                        weight[i] = far;
                        target.q = other.q;
                    }
                }
            }
            if (0.0f < weight[i]) {
                Quad point;
                vu0_q reach;

                point.q = target.q;
                walker_clip_foot_target(moby, vars, &point.q);
                reach = point.q;
                if (0.01f < squaredOf(apart(target.q, reach))) {
                    reach = apart(reach, Q(vars->feet[i]));
                    far = lengthXY(reach);
                    if (far < near_) {
                        weight[i] = 0.0f;
                    } else {
                        weight[i] = (far - near_) / (far_ - near_) * 100.0f;
                    }
                    /*
                     * FAKEMATCH: the disc compares the product with 0 and uses neither the result nor the length
                     * (nothing reads far from here on). flow deletes the arm and jump2 the branch; without the test
                     * the compare goes too.
                     */
                    if (isLess(0.0f, dotXYZ1(reach, *velocity))) {
                        far = -far;
                    }
                }
            }
            total += weight[i];
            if (most_weight < weight[i]) {
                best = i;
                most_weight = weight[i];
            }
        }
    }

    d = total * most_weight * 0.0001f;
    lift_scale = d * 0.5f + 1.0f;
    swing_scale = d * 0.25f + 1.0f;
    swing_scale = swing_scale < 2.0f ? swing_scale : 2.0f;
    lift_scale = lift_scale < 2.0f ? lift_scale : 2.0f;
    lift_scale += lerp_float_pal(1.0f, 5.0f, vars->f3C);
    swing_scale += lerp_float_pal(1.0f, 4.0f, vars->f3C);
    if (stepping) {
        target.q = lead.q;
        foot.q = added(vector_limit_length(flattened(vu0_scale_xyz(*velocity, vu0_const_x(0x41A00000))), (1.0f - lag) * 2.1f), target.q);
    }

    for (j = 0; j < 2; j++) {
        s = vars->stepping_leg[j];
        if (s != -1) {
            Quad point;
            f32 low;
            f32 mid;
            f32 high;
            Flag done;
            s32 hit;
            s32 down;
            f32 height;

            vars->step_frames[j]++;
            if (vu0_lane_w(Q(vars->step_target[j])) < 0.0f) {
                hit = 1;
            } else if (moby->parent->class_id == 0x2722) {
                hit = isTurn(moby, j);
            } else {
                hit = isParity(j);
            }
            if (urgent_weight < most_weight && vars->step_frames[j] >= 13) {
                vars->lift_z[j] = 0.0f;
            }
            low = swing_scale * 0.008f;
            mid = swing_scale * 0.012f;
            high = swing_scale * 0.8000001f;
            if (hit) {
                point.q = apart(Q(vars->step_point[j]), moby->pos);
                point.q = turned(point.q, turn.r);
                point.q = added(point.q, added(moby->pos, foot.q));
                walker_clip_foot_target(moby, vars, &point.q);
                *at(&vars->step_target[j]) = point.q;
            } else {
                point.q = *at(&vars->step_target[j]);
            }
            delta.q = apart(point.q, Q(vars->feet[s]));
            delta.q = vu0_set_z(delta.q, nil());
            math_velocity_approach_accel(&vars->horizontal_speed[j], lengthXY(delta.q), low, mid, high);
            step.q = vu0_resize_xy(&delta.q, vars->horizontal_speed[j]);
            Q(vars->feet[s]) = addedXY(Q(vars->feet[s]), step.q);
            done.b = 0;
            if (vars->lift_z[j] <= vec_z(Q(vars->feet[s])) && squaredOf(apart(Q(vars->feet[s]), target.q)) < 0.15f / lag) {
                done.b = isLessInt((s32)(lag * 12.0f), vars->step_frames[j]);
            }
            if (done.b) {
                vars->lift_z[j] = 0.0f;
            }
            if (isMore(vars->lift_z[j], vu0_lane_z(Q(vars->feet[s])))) {
                math_approach_accel(&vars->feet[s].z, &vars->vertical_speed[j], vars->lift_z[j], lift_scale * 0.004f, lift_scale * 0.010000001f, lift_scale * 0.3f);
            } else {
                f32 fall;

                vars->lift_z[j] = 0.0f;
                low = lift_scale * 0.010000001f;
                high = -(lift_scale * 0.8000001f);
                fall = vars->vertical_speed[j] - low;
                vars->vertical_speed[j] = fall < high ? high : fall;
                Q(vars->feet[s]) = vu0_add_z(Q(vars->feet[s]), vu0_float_x(vars->vertical_speed[j]));
            }
            if (hit) {
                f32 ground = walker_ground_height(Q(vars->feet[s]), &surf, vars->f18 + 1.5f);

                vars->ground[s] = ground;
                *at(&vars->step_target[j]) = withW(*at(&vars->step_target[j]), vu0_w_float(ground));
                vars->target_surface[j] = surf;
            } else {
                vars->ground[s] = vu0_lane_w(Q(vars->step_target[j]));
                surf = vars->target_surface[j];
            }
            if (isLessEq(vu0_lane_z(Q(vars->feet[s])), vars->ground[s] + 0.001f)) {
                /*
                 * FAKEMATCH: nothing reads down. It is set in both arms, so loop.c neither hoists its 1 nor joins it with
                 * the 1 of hit, and the disc makes the 1 here, behind the address.
                 */
                vars->grounded[s] = down = 1;
                vars->surface[s] = surf;
                Q(vars->feet[s]) = withZ(Q(vars->feet[s]), vu0_load_x(vars->ground[s]));
                if (vars->vertical_speed[j] < 0.0f) {
                    vars->impact[s] = vars->vertical_speed[j] * -0.3f;
                }
                if (isLessEq(vars->lift_z[j], vu0_lane_z(Q(vars->feet[s])))) {
                    if (vars->vertical_speed[j] < 0.0f) {
                        walker_foot_land_effects(moby, vars, s, surf);
                        if (!vars->sound_timer) {
                            sound_play_moby_pal(0, 0, moby);
                            vars->sound_timer = 8;
                        }
                    }
                    vars->stepping_leg[j] = -1;
                }
            } else {
                vars->grounded[s] = down = 0;
                if (walker_foot_above_deep_surface(vars, s, &surf)) {
                    vars->surface[s] = surf;
                } else if (!walker_foot_above_deep_surface(vars, s, 0)) {
                    vars->surface[s] = noSurface();
                }
                if (surf == 14) {
                    if (isLessEq(vu0_lane_z(Q(vars->feet[s])), vars->ground[s] + 0.2f)) {
                        walker_spawn_skid_dust(moby, vars, s);
                    }
                }
            }
            height = vu0_lane_z(Q(vars->feet[s]));
            if (isLess(walker_get_ride_margin(moby, vars), vars->body_z - height)) {
                f32 top = vars->body_z - walker_get_ride_margin(moby, vars);

                Q(vars->feet[s]) = withZ(Q(vars->feet[s]), vu0_float_x(top));
                vars->grounded[s] = 0;
                if (!walker_foot_above_deep_surface(vars, s, 0)) {
                    vars->surface[s] = noSurface();
                }
                vars->stepping_leg[j] = -1;
            }
            if (vars->stepping_leg[j] == -1) {
                vars->owner[s] = -1;
                vars->step_frames[j] = rand_int_pal(10, 25);
            }
        }
    }

    if (moby->state != 3) {
        for (i = 0; i < 4; i++) {
            if (vars->owner[i] == -1 && !vars->grounded[i]) {
                f32 ground = walker_ground_height(Q(vars->feet[i]), &surf, 0.6f);
                vars->ground[i] = ground;
                if (__builtin_fabsf(ground - vec_z(Q(vars->feet[i]))) < 0.5f) {
                    Q(vars->feet[i]) = withZ(Q(vars->feet[i]), vu0_float_x(ground));
                    vars->grounded[i] = 1;
                    vars->surface[i] = surf;
                } else {
                    if (walker_foot_above_deep_surface(vars, i, &surf)) {
                        vars->surface[i] = surf;
                    } else if (!walker_foot_above_deep_surface(vars, i, 0)) {
                        vars->surface[i] = -1;
                    }
                    if (isLess(vars->ground[i], vec_z(Q(vars->feet[i])))) {
                        f32 h;

                        step.q = vu0_const_x(0x3E23D70B);
                        Q(vars->feet[i]) = vu0_sub_z(Q(vars->feet[i]), step.q);
                        h = vec_z(Q(vars->feet[i]));
                        if (isLess(walker_get_ride_margin(moby, vars), vars->body_z - h)) {
                            f32 top = vars->body_z - walker_get_ride_margin(moby, vars);
                            Q(vars->feet[i]) = withZ(Q(vars->feet[i]), vu0_float_x(top));
                        }
                    }
                }
            }
        }
    }

    if (0.0f < most_weight) {
        s32 count = 1;

        for (j = 0; j < 2; j++) {
            if (vars->stepping_leg[j] >= 0) {
                for (k = 0; k < 2; k++) {
                    if (k != j && walker_leg_pairs[vars->stepping_leg[j]][k] == best) {
                        j = 2;
                        break;
                    }
                }
                break;
            }
            timer_tick_pal(&vars->step_frames[j]);
            count = count < vars->step_frames[j] ? vars->step_frames[j] : count;
        }
        if (j == 2 && (total_threshold < total || count == 0)) {
            s32 played = 0;

            for (j = 0; j < 2; j++) {
                f32 height;
                f32 along;

                i = walker_leg_pairs[best][j];
                if ((vars->stepping_leg[j] < 0 || vars->stepping_leg[j] == i) && (i != best && weight[i] < partner_weight) == 0) {
                    if (!played) {
                        sound_play_moby_pal(2, 0, moby);
                        played = 1;
                    }
                    vars->step_frames[j] = 0;
                    vars->stepping_leg[j] = i;
                    vars->vertical_speed[j] = 0.0f;
                    vars->horizontal_speed[j] = 0.0f;
                    vars->owner[i] = j;
                    if (vars->grounded[i]) {
                        along = dotXYZ(apart(get(&vars->feet[i]), moby->pos), *velocity);
                        vars->lift_z[j] = vu0_lane_z(Q(vars->feet[i]));
                        height = vu0_lane_z(Q(vars->feet[i])) - vars->body_z;
                        if (height < 0.0f) {
                            height = -height;
                            if (0.0f < along) {
                                height = height * 0.5f + 1.0f;
                            } else if (along <= 0.0f) {
                                height = 1.0f - height * 1.5f;
                            }
                        } else if (along <= 0.0f) {
                            height = height + height + 1.0f;
                        } else if (0.0f < along) {
                            height = 1.0f - height * 3.0f;
                        }
                    } else {
                        vars->lift_z[j] = vars->body_z;
                        height = 0.0f;
                    }
                    {
                        f32 share = speed * -0.25f;
                        f32 lift = share * height + 1.0f;

                        lift = lift < 1.5f ? lift : 1.5f;
                        lift = lift > 0.375f ? lift : 0.375f;
                        vars->lift_z[j] += lift;
                    }
                    Q(vars->step_point[j]) = vu0_turn_point(Q(vars->rest_offsets[i]), moby->mtx.r, moby->pos);
                    Q(vars->step_point[j]) = withZ(Q(vars->step_point[j]), vu0_load_x(vars->lift_z[j]));
                    walker_clip_foot_target(moby, vars, &Q(vars->step_point[j]));
                    Q(vars->step_target[j]) = Q(vars->step_point[j]);
                    Q(vars->step_target[j]) = withW(Q(vars->step_target[j]), vu0_w_const(0xBF80));
                    vars->target_surface[j] = -1;
                }
            }
        }
    }
}
