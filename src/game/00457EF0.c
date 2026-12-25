/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0xAC];
    u8 *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 classId;
} Moby;

typedef struct {
    u8 pad0[0x1AFC];
    f32 f1AFC;
    u8 pad1B00[0x22F0 - 0x1B00];
    Moby *f22F0;
    u8 pad22F4[0x2318 - 0x22F4];
    s32 f2318;
} Player;

typedef struct {
    vu0_q m[3];
    vu0_q pos;
    u8 pad40[0xBC - 0x40];
    void *moby;
    vu0_q offset;
    f32 angles[4];
    u16 flags;
    u8 padE2[0x124 - 0xE2];
    f32 distance;
    f32 speed;
    u8 pad12C[4];
    Player *player;
} Camera;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q point;
    vu0_q center;
} Hit;

f32 D_0021ECFC = 0.4f;
f32 D_0021ED00 = 0.2f;
extern Hit D_00239740;
extern vu0_q D_00239760;
extern vu0_q D_00239770;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00443A38(vu0_q *, f32, s32, void *, s32);
extern s32 func_00444C98(vu0_q *, vu0_q *);
extern f32 collision_sweep_sphere(f32, vu0_q, vu0_q, s32, void *);
extern void math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The length of a vector, for a sum that shares ACC. */
static __inline__ f32 length_acc(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_square(v), vu0_ones(), acc);

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The squared length of a vector. */
static __inline__ f32 squared(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_square(v), vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The three rows of a turn by three angles. */
static __inline__ void euler_rows(vu0_q *rows, const f32 *angle) {
    vu0_q lanes, xy;
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    rows[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    rows[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    rows[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* Places a camera for an eye point and the point it turns about: pulls the eye in where the way from that point hits something and, if
 * the camera has an offset, puts it that far back, shortening the distance smoothly around obstacles. */
void func_00457EF0(Camera *camera, vu0_q eye, vu0_q pivot) {
    vu0_q back, near, beside;
    vu0_q start = eye;
    Player *player = camera->player;
    f32 length = length_of(camera->offset);
    f32 distance = length;

    if (player->f1AFC < 1.15f) {
        if (fabs_asm(squared(vu0_sub_xyz(eye, pivot))) > 0.01f) {
            f32 reach = collision_sweep_sphere(D_0021ECFC, pivot, eye, 0x10004, camera->moby);

            if (reach < 1.0f) {
                if (D_00239740.moby == 0 || reach > 0.0f)
                    eye = D_00239740.center;
            }
        }
    }
    if (length == 0.0f) {
        camera->pos = eye;
        return;
    }
    if (camera->flags & 4) {
        camera->flags &= ~4;
        math_approach_accel(&camera->distance, &camera->speed, 0.0f, 0.022222223f, 0.044444446f, 1.3333334f);
    } else {
        back = vu0_turn(camera->offset, camera->m);
        back = vu0_resize_at(&back, length + 0.5f);
        back = vu0_add_xyz(back, start);
        if (coll_test_line(&eye, &back, 4, camera->moby, 0)) {
            const vu0_q *at = &D_00239740.point;
            vu0_q point = *at;

            if (D_00239740.moby != 0 && D_00239740.moby->classId != 0xD54 && D_00239740.moby->classId != 0x268B && D_00239740.moby->classId != 0x2667 &&
                func_00443A38(&camera->pos, 0.51f, 0, camera->moby, 0)) {
                distance = length_acc(vu0_sub_xyz(start, point)) - 0.5f;
            } else if (coll_test_line(&eye, &back, 2, camera->moby, 0)) {
                if (D_00239740.moby == 0 || D_00239740.moby->classId != 0x2667)
                    distance = length_acc(vu0_sub_xyz(start, D_00239740.point)) - 0.5f;
            }
            if (distance < 0.0f) {
                camera->pos = eye;
                return;
            }
        }
        if (func_00444C98(&eye, &back)) {
            distance = length_acc(vu0_sub_xyz(start, D_00239760)) - 0.5f;
            if (distance < 0.0f) {
                camera->pos = eye;
                return;
            }
        }
        if (distance < camera->distance) {
            camera->distance = distance;
            camera->speed = 0.0f;
        } else if (distance > camera->distance) {
            camera->speed = camera->speed > 0.0f ? camera->speed : 0.0f;
            math_approach_accel(&camera->distance, &camera->speed, distance, 0.0055555557f, 0.0055555557f, 0.33333334f);
        }
    }
    camera->pos = vu0_turn(camera->offset, camera->m);
    near = vu0_copy(vu0_resize_at(&camera->pos, camera->distance - 1.0f));
    camera->pos = vu0_resize_at(&camera->pos, camera->distance);
    camera->pos = vu0_add_xyz(camera->pos, start);
    beside = vu0_add_xyz(near, eye);
    if (player->f2318 == 0xD && player->f22F0->fAC[0x12]) {
        if (collision_sweep_sphere(D_0021ED00, beside, camera->pos, 0x20004, camera->moby) < 1.0f)
            camera->pos = D_00239770;
    }
    {
        vu0_q turn[3];
        s32 acc;

        euler_rows(turn, camera->angles);
        {
            vu0_q x = camera->m[0], y = camera->m[1], z = camera->m[2];

            camera->m[0] = vu0_turn_row(turn[0], x, y, z, acc);
            camera->m[1] = vu0_turn_row(turn[1], x, y, z, acc);
            camera->m[2] = vu0_turn_row(turn[2], x, y, z, acc);
        }
    }
}
