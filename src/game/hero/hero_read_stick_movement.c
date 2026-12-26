/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0xC0];
    vu0_q basis[3];
} Camera;

typedef struct {
    u8 pad0000[0xB0];
    f32 angle[4];
    u8 pad00C0[0x120 - 0xC0];
    f32 stick_x;
    f32 stick_y;
    u8 pad0128[0x5F4 - 0x128];
    s16 strafing;
    u8 backwards;
    u8 direction;
    u8 pad05F8[0x1780 - 0x5F8];
    f32 speed;
    u8 pad1784[0xC];
    vu0_q move;
    f32 heading;
    u8 pad17A4[0x1AE0 - 0x17A4];
    s32 mode;
    u8 pad1AE4[0x25CC - 0x1AE4];
    s32 state;
    u8 pad25D0[0x2659 - 0x25D0];
    u8 frame;
    u8 pad265A[0x2CE8 - 0x265A];
    f32 camera_angle;
    u8 pad2CEC[4];
    vu0_q camera_basis[3];
    u8 pad2D20[0x2E08 - 0x2D20];
    f32 stick_length;
    u8 pad2E0C[0x2EF0 - 0x2E0C];
    Camera *camera;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    s32 controller;
} Player;

extern f32 hero_get_heading(Player *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 func_00515718(Player *);
extern void hero_set_point_height(Player *, vu0_q *, vu0_q *, f32);

/* The stick in the frame of the camera: x and y exchanged and turned round. */
static __inline__ vu0_q quarter(vu0_q v)
{
    f32 x = -vec_y(v);
    f32 y = -vec_x(v);

    v = vu0_set_x(v, vu0_float_x(x));
    v = vu0_set_y(v, vu0_float_x(y));
    v = vu0_set_z(v, vu0_const_x(0));
    v = vu0_set_w(v, vu0_w_bits(0));
    return v;
}

/* Whether one axis is pushed far while the other is nearly centred. */
static __inline__ s32 far_y(vu0_q v)
{
    s32 r = fabs_asm(vec_y(v)) > 0.7f && fabs_asm(vec_x(v)) < 0.12f;
    return (u8)r;
}

static __inline__ s32 far_x(vu0_q v)
{
    s32 r = fabs_asm(vec_x(v)) > 0.7f && fabs_asm(vec_y(v)) < 0.12f;
    return (u8)r;
}

static __inline__ s32 is_zero(vu0_q v)
{
    s32 r = vec_x(v) == 0.0f && vec_y(v) == 0.0f;
    return (u8)r;
}

/* The length of a vector's x and y. */
static __inline__ f32 length_xy(vu0_q v)
{
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_mul(v, v));

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* Sets the x of the vector at v. */
static __inline__ void set_x_at(vu0_q *v, vu0_q x)
{
    *v = vu0_set_x(*v, x);
}

/* Sets the y of the vector at v. */
static __inline__ void set_y_at(vu0_q *v, vu0_q y)
{
    *v = vu0_set_y(*v, y);
}

/* Turns the left stick into the player's wanted movement: its heading relative
 * to the camera, its direction and a speed of the stick's length times scale.
 * In mode 1 a small push off an axis is ignored. While strafing it also notes
 * which of four directions the stick points. */
void hero_read_stick_movement(Player *player, s32 mode, f32 scale)
{
    vu0_q stick = pcpyld_asm(0, vu0_xy_mixed(player->stick_x, -player->stick_y));
    vu0_q turned;
    f32 length;

    if (mode == 1) {
        if (far_y(stick)) {
            set_x_at(&stick, vu0_const_x(0));
        }
        if (far_x(stick)) {
            set_y_at(&stick, vu0_const_x(0));
        }
    }
    length = length_xy(stick);
    if (length > 1.0f) {
        stick = vu0_scale_xyz(stick, vu0_float_x(1.0f / length));
    }
    if (is_zero(stick)) {
        vu0_q xy;

        player->speed = 0.0f;
        if (player->frame != 0) {
            player->heading = hero_get_heading(player);
        } else {
            player->heading = player->angle[2];
        }
        xy = vu0_pair_const_q(0x3F800000, 0);
        player->move = vu0_turn(vu0_join(xy, vu0_pair_const_q(0, 0)), player->camera->basis);
        return;
    }
    {
        f32 y = vec_y(stick);
        f32 x = vec_x(stick);

        player->heading = math_atan2(-y, -x);
        if (player->strafing != 0 ||
            (player->mode == 1 && pad_pressed_within(40, 2, 0, player->controller) != 0 &&
             func_00515718(player) != 1 && func_00515718(player) != 15)) {
            if (player->state != 16) {
                s32 direction = 2;
                f32 angle = math_atan2(x, y);

                if (angle_distance(angle, 1.5707964f) < 1.0471976f) {
                    direction = 3;
                } else if (angle_distance(angle, 0.0f) < 0.7853982f) {
                    direction = 1;
                } else if (angle_distance(angle, 3.1415927f) < 0.7853982f) {
                    direction = 0;
                }
                player->direction = direction;
                if (direction == 3 && player->stick_length > 0.05f) {
                    player->backwards = 1;
                } else {
                    player->backwards = 0;
                }
            }
        }
    }
    player->heading = angle_add(player->heading, player->camera_angle);
    turned = quarter(stick);
    player->move = vu0_turn(turned, player->camera_basis);
    hero_set_point_height(player, &player->move, &player->move, 0.0f);
    {
        vu0_q unit = player->move;

        vu0_normalize(&unit);
        player->move = unit;
    }
    player->speed = scale * length_xy(turned);
}
