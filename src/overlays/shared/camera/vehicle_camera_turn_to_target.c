/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_04.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xBC - 0x20];
    s16 kind;
    u8 padBE[0xF8 - 0xBE];
    f32 heading;
} Moby;

typedef struct {
    u8 pad00[0x2DC];
    s16 type;
    u8 pad2DE[0x2F0 - 0x2DE];
    f32 speed;
    u8 pad2F4[0x324 - 0x2F4];
    s32 *kind;
} Vehicle;

typedef struct {
    u8 pad00[0x20];
    Moby *target[4];
    u8 pad30[0x10];
    f32 side[4];
    f32 side_speed[4];
    u8 pad60[0x40];
    f32 view[4];
    f32 last_speed[4];
    u8 padC0[0x20];
    f32 target_z[4];
} CameraVars;

typedef struct {
    u8 pad00[0x1C];
    CameraVars *vars;
} CameraRow;

typedef struct {
    vu0_q axes[3];
    vu0_q position;
    u8 pad40[0x30];
    u8 *follow_data;
    u8 pad74[0x10];
    s16 row;
    u8 pad86[0xE];
    s32 player;
} Camera;

typedef struct {
    u8 pad00[0x100];
    f32 stick_x;
} Pad;

typedef struct {
    u8 pad00[0x2EF0];
    Moby *moby;
    u8 pad2EF4[0xC];
    Pad *pad;
    u8 pad2F04[0xC];
    s32 index;
} Player;

typedef struct {
    u8 pad00[0xA8];
    u8 invert[8];
} Settings;

typedef struct {
    s32 f00;
    f32 (*speed)(Moby *);
} Hook;

extern CameraRow *D_00222390;
extern Settings game_settings;
extern s32 camera_invert_yaw[][10];
extern f32 vehicle_camera_fov_by_kind_l04[];
extern Player *local_hero_get(s32);
extern Vehicle *vehicle_find_by_moby(Moby *);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_add(f32, f32);
extern Hook *class_vtable_get(s32, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern void camera_set_fov(s32, s32, s32, f32, f32, f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* The axes of a camera that looks from one point to another. */
static __inline__ void look(vu0_q *axes, vu0_q from, vu0_q to, vu0_q up) {
    vu0_q front = unit_of(vu0_sub_xyz(to, from));
    vu0_q side = unit_of(cross(up, front));

    axes[0] = front;
    axes[1] = side;
    axes[2] = cross(front, side);
}

/* A level offset of a length in a direction. */
static __inline__ vu0_q level_offset(vu0_q offset, f32 *sc, f32 angle, f32 length) {
    s32 vf15;

    vu0_sin_cos(angle, sc, vf15);
    return vu0_set_xyz(offset, vu0_join(vu0_quad_floats(sc[1] * length, sc[0] * length), vu0_pair_const_q(0, 0)));
}

/* Turns a vehicle camera towards its target: sets the field of view for the kind of vehicle, moves the point it looks at
   sideways with the stick on one kind, and makes the three axes from the camera's position. */
void vehicle_camera_turn_to_target(Camera *camera) {
    f32 sc[2];
    vu0_q offset;
    vu0_q aim;
    CameraVars *vars;
    Player *hero;
    Moby *target;
    Moby *moby;
    f32 *height;
    vu0_q xy;
    vu0_q up;
    s32 player;
    s32 steered = 1; /* the kind of vehicle whose camera follows the stick */
    f32 view;

    player = camera->player;
    view = 80.0f;
    vars = D_00222390[camera->row].vars;
    offset = 0;
    hero = local_hero_get(player);
    xy = vu0_pair_const_q(0, 0);
    up = vu0_join(xy, vu0_pair_const_q(0x3F800000, 0));
    height = (f32 *)(camera->follow_data + 0x90);
    target = vars->target[player];
    if (target != 0) {
        Vehicle *vehicle;
        s32 kind;

        moby = target;
        vehicle = vehicle_find_by_moby(moby);
        view = vehicle_camera_fov_by_kind_l04[vehicle->type];
        kind = *vehicle->kind;
        if (kind == steered) {
            s32 index = hero->index;
            s32 set = game_settings.invert[index];
            f32 gain = 0.012f;
            f32 sign = 1.0f;
            f32 stick, goal;

            if (camera_invert_yaw[set][index] != 0) {
                sign = -1.0f;
            }
            if (set == 0) {
                sign = 1.0f;
            }
            stick = hero->pad->stick_x * sign;
            if (stick > 0.01f) {
                goal = -1.4f;
            } else if (stick < -0.01f) {
                goal = 1.4f;
            } else {
                goal = 0.0f;
                gain = 0.009f;
            }
            offset = 0;
            game_spring(&vars->side[player], &vars->side_speed[player], goal, gain, 0.4f, 0.1f);
            offset = level_offset(offset, sc, angle_add(target->heading, 1.5707964f), vars->side[player]);
        } else if (kind == 0) {
            f32 speed = class_vtable_get(moby->kind, 0, 8)->speed(moby) * 0.016666668f;

            if (speed < vehicle->speed && vars->last_speed[player] <= vehicle->speed) {
                math_approach(&vars->view[player], 97.0f, 0.29088822f);
            } else {
                math_approach(&vars->view[player], vehicle_camera_fov_by_kind_l04[0], 0.08726647f);
            }
            view = vars->view[player];
            vars->last_speed[player] = vehicle->speed;
        }
    } else {
        moby = hero->moby;
    }
    camera_set_fov(camera->player, 0, 0, view * 0.017453292f, 0.005f, 0.2f, 0.0f);
    aim = vu0_set_z(moby->position, vu0_load_x(*(f32 *)((u8 *)vars + (camera->player << 2) + 0xE0)));
    aim = vu0_add_z(aim, vu0_load_x(*height));
    look(camera->axes, camera->position, vu0_add_xyz(aim, offset), up);
}
