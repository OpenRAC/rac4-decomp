/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_04.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    s32 type;
    u8 pad4[0x50 - 0x4];
    vu0_q offset;
    u8 pad60[0xC0 - 0x60];
    f32 (*pitch)(Moby *);
} Kind;

typedef struct {
    u8 pad0[0x2E0];
    u8 airborne;
    u8 pad2E1[0x2F0 - 0x2E1];
    f32 speed;
    u8 pad2F4[0x324 - 0x2F4];
    Kind *kind;
} Vehicle;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xBC - 0x20];
    s16 class;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
    f32 turn[3];
};

typedef struct {
    u8 pad0[0x20];
    Moby *target[4];
    u8 pad30[0x30];
    f32 tilt[4];
    f32 tilt_speed[4];
    f32 pull[4];
    f32 pull_speed[4];
    f32 view[4];
    u8 padB0[0x10];
    f32 extra[4];
    u8 padD0[0x10];
    f32 height[4];
    f32 height_speed[4];
    s32 count[4];
} Vars;

typedef struct {
    u8 pad0[0x1C];
    Vars *vars;
} Row;

typedef struct {
    u8 pad0[0x70];
    vu0_q offset;
} Data;

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
    u8 pad40[0x70 - 0x40];
    Data *data;
    u8 pad74[0x84 - 0x74];
    s16 row;
    u8 pad86[0x94 - 0x86];
    s32 player;
} Camera;

typedef struct {
    s32 (*f0)(Moby *);
    f32 (*f4)(Moby *);
} VehicleCameraHooks;

typedef struct {
    u8 pad0[0x14];
    f32 height;
} Info;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
} Player;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q point;
    vu0_q pushed;
    vu0_q normal;
} Hit;

extern Row *D_L01_00222A90;
extern f32 D_L04_003A55B0[];
extern Hit collision_hit;

extern Player *local_hero_get_pal(s32);
extern Vehicle *vehicle_find_by_moby(Moby *);
extern VehicleCameraHooks *class_vtable_get_pal(s32, s32, s32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern Info *moby_get_damage_vars_pal(void *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern s32 coll_sphere_push(vu0_q *, s32, s32, f32);

/* The vector (0, 0, 1, 0). */
static __inline__ vu0_q z_axis(void) {
    vu0_q xy = vu0_pair_const_q(0, 0);

    return vu0_join(xy, vu0_pair_const_q(0x3F800000, 0));
}

/* The difference of a vector and one in memory. */
static __inline__ vu0_q diff(vu0_q a, const vu0_q *b) {
    return vu0_sub_xyz(a, *b);
}

/* v scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    r = v;
    vu0_normalize(&r);
    return r;
}

/* The squared distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), &saved[0]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* v transformed by a matrix. */
static __inline__ vu0_q transform(vu0_q v, const vu0_q *m) {
    vu0_q out[2];

    out[0] = vu0_turn4(v, m);
    return out[0];
}

/* The vector (x, y, z, w). */
static __inline__ vu0_q set(f32 x, f32 y, f32 z, f32 w) {
    vu0_q zw = vu0_pair_mixed(z, w);

    return vu0_join(vu0_quad_floats(x, y), zw);
}

/* The cross product of a and b. */
static __inline__ vu0_q cross(vu0_q a, const vu0_q *b) {
    return vu0_cross_xyz(*b, a, *b);
}

/* Writes the difference of two vectors to *out. */
static __inline__ void sub(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

/* Writes the sum of two vectors to *out. */
static __inline__ void add(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

/* Copies a vector. */
static __inline__ void copy(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Moves a camera that follows a vehicle: takes the offset for the kind of vehicle, tilts it, eases towards it and keeps the camera out of walls. */
void vehicle_follow_camera_update(Camera *self) {
    vu0_q offset, up, step,  side, position, focus, before, to;
    s32 player = self->player;
    s32 smooth = 0;
    Vars *vars = D_L01_00222A90[self->row].vars;
    f32 pitch = 0.0f;
    f32 pull = 0.0f;
    f32 extra = 0.0f;
    Player *hero;
    Moby *moby;
    vu0_q *eased, *from;
    Info *info;
    s32 hit;

    up = z_axis();
    hero = local_hero_get_pal(player);
    offset = vu0_unit_r();
    if (vars->target[player] != 0) {
        Vehicle *vehicle;
        Kind *kind;

        moby = vars->target[player];
        vehicle = vehicle_find_by_moby(moby);
        kind = vehicle->kind;
        offset = kind->offset;
        if (kind->type == 1) {
            if (kind->pitch != 0) {
                pitch = kind->pitch(moby);
            } else {
                pitch = moby->turn[1];
            }
        } else if (kind->type == 0) {
            f32 tilt = 0.0f;
            f32 back = 0.0f;
            VehicleCameraHooks *hook = class_vtable_get_pal(moby->class, 0, 8);

            smooth = 1;
            if (vehicle->airborne != 0) {
                tilt = 15.0f;
                back = 1.5f;
            }
            game_spring(&vars->tilt[player], &vars->tilt_speed[player], tilt, 0.0020943952f, 0.02792527f, 0.0f);
            game_spring(&vars->pull[player], &vars->pull_speed[player], back, 0.00504f, 0.14400001f, 0.0f);
            pull = vars->pull[player];
            pitch = vars->tilt[player] * 0.017453292f;
            vars->count[player]++;
            if (hook->f0(moby) == 0 && hook->f4(moby) * 0.020000001f < vehicle->speed && vars->count[player] < 42) {
                if (vehicle->airborne != 0) {
                    vars->extra[player] = -1.25f;
                } else {
                    vars->extra[player] = -0.5f;
                }
            } else {
                vars->extra[player] = -1.5f;
            }
            if (vars->view[player] == D_L04_003A55B0[0]) {
                vars->count[player] = 0;
            }
            extra = vars->extra[player];
        }
    } else {
        moby = hero->moby;
    }
    position = moby->position;
    position = vu0_set_w(position, vu0_w_bits(0x3F800000));
    if (smooth) {
        game_spring(&vars->height[self->player], &vars->height_speed[self->player], vec_z(position), 0.16000001f, 0.060000002f, 0.0f);
        position = vu0_set_zf(position, vars->height[self->player]);
    } else {
        vars->height[self->player] = vec_z(position);
    }
    offset = vu0_add_x(offset, vu0_float_x(pull + extra));
    eased = &self->data->offset;
    before = self->position;
    if (pitch != 0.0f) {
        f32 sc[2];
        s32 vf15;

        vu0_sin_cos(pitch, sc, vf15);
        offset = set(sc[1] * vu0_lane_x(offset) - sc[0] * vu0_lane_z(offset), vu0_lane_y_fp(offset),
                     sc[0] * vu0_lane_x(offset) + sc[1] * vu0_lane_z(offset), 1.0f);
    }
    {
        vu0_q m[4];
        vu0_q back;

        back = vu0_scale_xyz(moby->basis[0], vu0_const_x(0xBF800000));
        side = unit_of(cross(up, &back));
        m[1] = side;
        m[2] = up;
        back = vu0_cross_xyz(up, side, up);
        m[0] = back;
        m[3] = position;
        to = transform(offset, m);
    }
    to = vu0_sub_xyz(to, position);
    *eased = vu0_lerp_xyz(*eased, to, vu0_const_x(0x3D3851EC));
    self->position = vu0_add_xyz(position, *eased);
    focus = 0;
    from = &focus;
    info = moby_get_damage_vars_pal(moby);
    if (info != 0) {
        focus = vu0_scale_xyz(moby->basis[2], vu0_load_x(info->height));
    }
    focus = vu0_add_xyz(focus, position);
    hit = 0;
    if (coll_test_line(from, &self->position, 4, moby, 0)) {
        vu0_q d;

        sub(&d, &focus, &collision_hit.point);
        step = d;
        step = vu0_resize_at(&step, 0.02f);
        add(&self->position, &collision_hit.point, &step);
        hit = 1;
    }
    if (hit == 0 && coll_test_line(&before, &self->position, 4, 0, 0) && distance2(before, self->position) < 256.0f) {
        vu0_q d;

        d = diff(before, &collision_hit.point);
        step = vu0_resize_copy(d, 0.02f);
        add(&self->position, &collision_hit.point, &step);
    }
    if (coll_sphere_push(&self->position, 4, 0, 0.25f)) {
        copy(&self->position, &collision_hit.pushed);
        if (collision_hit.moby != 0 && collision_hit.moby->class == 0x1AD6) {
            vu0_q push = unit_of(collision_hit.normal);

            push = vu0_scale_xyz(push, vu0_const_x(0x3E800000));
            self->position = vu0_add_xyz(self->position, push);
        }
    }
}
