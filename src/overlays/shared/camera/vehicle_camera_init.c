/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_04.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x9C];
    s16 classId;
    u8 padBE[2];
    vu0_q axes[3];
} Moby;

typedef struct {
    u8 pad0[0x50];
    vu0_q offset;
} Seat;

typedef struct {
    u8 pad0[0x2B0];
    Moby *moby;
    u8 pad2B4[0x28];
    s16 kind;
    u8 pad2DE[0x46];
    Seat *seat;
} Vehicle;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
    Vehicle *vehicle;
} Player;

typedef struct {
    vu0_q v;
    f32 length;
    u8 pad14[0xC];
} Offset;

typedef struct {
    u8 pad0[0x70];
    Offset offset;
    f32 height;
    s32 f94;
    s32 f98;
} VehicleCameraData;

typedef struct {
    vu0_q axes[3];
    vu0_q position;
    u8 pad40[0x30];
    VehicleCameraData *data;
    u8 pad74[0x10];
    s16 type;
    u8 pad86[0xE];
    s32 player;
} Camera;

typedef struct {
    u8 pad0[0x20];
    Moby *target[8];
    s32 f40[4];
    s32 f50[4];
    u8 pad60[0x40];
    f32 angle[4];
    u8 padB0[0x30];
    f32 z[4];
    s32 fF0[4];
} VehicleCameraShared;

typedef struct {
    u8 pad0[0x1C];
    VehicleCameraShared *shared;
} CameraType;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q point;
    vu0_q pushed;
} Hit;

typedef struct {
    u8 pad0[0x14];
    f32 height;
} Record;

extern CameraType *D_00222390;
extern f32 vehicle_camera_height_offset;
extern f32 vehicle_camera_heights_by_kind[];
extern Hit collision_hit;
extern Player *local_hero_get(s32);
extern s32 func_L00_006A9E60(void);
extern Record *moby_get_damage_vars(Moby *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 coll_sphere_push(vu0_q *, f32, s32, s32);

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_square(v);

    return vu0_sqrt_into(vu0_sum_lo_xyz(squares, vu0_ones()), saved, squares);
}

static __inline__ vu0_q length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = v;

    root = vu0_sqrt_into(vu0_sum_xy(vu0_mul(v, v)), saved, root);
    return root;
}

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ vu0_q transform(vu0_q v, const vu0_q *m) {
    vu0_q saved[1];
    vu0_q r = vu0_turn4(v, m);

    saved[0] = r;
    return r;
}

static __inline__ vu0_q backward(vu0_q v) {
    return vu0_scale_xyz(v, vu0_lit_x(-1.0f));
}

static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q position) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = position;
}

static __inline__ void add(vu0_q *out, const vu0_q *a, vu0_q b) {
    *out = vu0_add_xyz(*a, b);
}

/* The point of an object that the camera looks at: its position, raised along its up axis when it has a record. */
static __inline__ void find_focus(vu0_q *out, Moby *target, const vu0_q *axes) {
    Record *record;

    *out = 0;
    record = moby_get_damage_vars(target);
    if (record != NULL) {
        *out = vu0_scale_xyz(axes[2], vu0_load_x(record->height));
    }
    add(out, out, target->position);
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;
    s32 acc;

    vu0_normalize_sum(&r, vu0_sum_acc(vu0_square(r), vu0_ones(), acc));
    return r;
}

static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* The axes of an object that looks from one point to another. */
static __inline__ void look(vu0_q *axes, vu0_q from, vu0_q to, vu0_q up) {
    vu0_q front = unit_of(vu0_sub_xyz(to, from));
    vu0_q side = unit_of(cross(up, front));

    axes[0] = front;
    axes[1] = side;
    axes[2] = cross(front, side);
}

/* Sets up a camera that follows the player's vehicle, or the object the player controls: behind it, out of walls, and turned to it. */
void vehicle_camera_init(Camera *camera) {
    vu0_q basis[4];
    vu0_q focus;
    vu0_q up;
    s32 id = camera->player;
    Player *player;
    VehicleCameraData *data;
    Offset *offset;
    f32 *height;
    VehicleCameraShared *shared;
    Moby *target;
    vu0_q *axes;

    up = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F800000, 0));
    player = local_hero_get(id);
    data = camera->data;
    offset = &data->offset;
    height = &data->height;
    shared = D_00222390[camera->type].shared;
    data->f94 = 0;
    data->f98 = 0;
    shared->angle[id] = 90.0f;
    if (player->vehicle != NULL) {
        target = player->vehicle->moby;
        shared->target[id] = target;
        data->offset.v = player->vehicle->seat->offset;
        *height = vehicle_camera_heights_by_kind[player->vehicle->kind];
        if (func_L00_006A9E60()) {
            *height += vehicle_camera_height_offset;
        }
        vu0_store_x(&offset->length, length(offset->v));
    } else {
        data->offset.v = 0;
        offset->length = 0.0f;
        *height = 0.0f;
        target = player->moby;
    }
    axes = target->axes;
    set_rows(basis, backward(axes[0]), backward(axes[1]), axes[2], target->position);
    shared->z[id] = vu0_lane_z(target->position);
    shared->fF0[id] = 0;
    camera->position = transform(offset->v, basis);
    find_focus(&focus, target, axes);
    if (coll_test_line(&focus, &camera->position, 4, NULL, 0)) {
        if (collision_hit.moby == NULL || collision_hit.moby->classId == 0x1AD6) {
            vu0_q way = vu0_sub_xyz(focus, collision_hit.point);

            way = vu0_resize_at(&way, 0.02f);
            up = way;
            add(&camera->position, &collision_hit.point, up);
        }
    }
    if (coll_sphere_push(&camera->position, 0.15f, 4, 0)) {
        if (collision_hit.moby == NULL || collision_hit.moby->classId == 0x1AD6) {
            camera->position = collision_hit.pushed;
        }
    }
    {
        vu0_q delta = vu0_sub_xyz(camera->position, target->position);

        offset->v = delta;
        vu0_store_x(&offset->length, length_xy(delta));
    }
    look(camera->axes, camera->position, vu0_add_z(target->position, vu0_load_x(*height)), up);
    shared->f40[id] = 0;
    shared->f50[id] = 0;
}
