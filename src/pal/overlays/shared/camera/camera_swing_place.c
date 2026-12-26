/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef union {
    vu0_q q;
    struct {
        f32 x, y, z, w;
    } f;
} Vec;

typedef struct {
    u8 pad0[0x10];
    Vec position;
    u8 pad20[1];
    u8 group;
    u8 pad22[0xBC - 0x22];
    s16 class_id;
    u8 padBE[0xF8 - 0xBE];
    f32 yaw;
    u8 padFC[4];
} Moby;

typedef struct {
    u8 pad0[0x40];
    Vec position;
    u8 pad50[8];
    f32 yaw;
    u8 pad5C[0x100 - 0x5C];
    s32 state;
    u8 pad104[0x138 - 0x104];
    Moby *anchor;
    u8 pad13C[4];
    f32 reach;
} Hero;

typedef struct {
    u8 pad0[0x150];
    Hero hero;
    u8 pad2A0[0x470 - 0x150 - sizeof(Hero)];
} View;

typedef struct {
    f32 distance;
    f32 speed;
    f32 height;
} Spring;

typedef struct {
    u8 pad0[0x30];
    vu0_q direction;
    s32 kind;
    Moby *moby;
} Swing;

typedef struct {
    u8 pad0[0x40];
    Swing swing;
    u8 pad90[0xA0 - 0x90];
    f32 follow[6];
    f32 yaw[2];
} Vars;

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
    u8 pad40[0x30];
    Vars *vars;
    u8 pad74[0x94 - 0x74];
    s32 view;
} Camera;

extern View cameras[];
extern u16 *D_L01_0028C0E0[];
extern Moby *D_002214F4;
extern f32 camera_spring_angle(f32, f32, f32 *, f32, f32, f32);
extern void math_approach(f32 *, f32, f32);
extern f32 math_atan2_pal(f32, f32);

/* The part of a range that a value covers, 0 to 1, on one line because of the division's padding. */
static __inline__ f32 share_of(f32 value, f32 range) {
    value = value > range ? range : value; return (value < 0.0f ? 0.0f : value) / range;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ vu0_q length_x(vu0_q v) {
    vu0_q saved[2];

    saved[1] = vu0_sqrt_slot_x(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved);
    return saved[1];
}

/* Sets x and y to the direction of an angle, z to 0. */
static __inline__ void face(vu0_q *direction, f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *direction = vu0_set_xyz(*direction, vu0_join(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const_q(0, 0)));
}

/* Turns the camera's yaw towards an angle. */
static __inline__ void turn_to(f32 *yaw, f32 angle) {
    yaw[0] = camera_spring_angle(yaw[0], angle, yaw + 1, 0.00125f, 0.175f, 0.0f);
}

/* Places the swing camera: while the hero swings it turns the yaw towards the next swing target of the anchor's group, otherwise along the hero's facing, and stands behind the hero at the follow distance and height. facing is read before it is set, as on the disc: only its w is left. */
void camera_swing_place(Camera *camera) {
    Vars *vars = camera->vars;
    View *view = &cameras[camera->view];
    Hero *hero = &view->hero;
    Swing *swing = &vars->swing;
    f32 *follow = vars->follow;
    f32 *yaw = vars->yaw;
    f32 distance, height;
    vu0_q position;

    if (hero->anchor != 0 && hero->state == 0x2B) {
        f32 rise = vu0_lane_z(hero->anchor->position.q) - vu0_lane_z(hero->position.q);
        f32 part = share_of(rise, hero->reach);

        distance = part + 3.65f;
        height = part + part;
    } else {
        distance = 6.0f;
        height = 2.0f;
    }
    math_approach(&camera->vars->follow[0], distance, 0.16000001f);
    math_approach(&camera->vars->follow[4], height, 0.080000006f);
    math_approach((f32 *)((u8 *)camera->vars + 0x8C), height - 0.5f, 0.16000001f);
    if (hero->state == 0x2B) {
        Moby *anchor = hero->anchor;

        if (anchor != 0 && anchor->group == 0xFF) {
            turn_to(yaw, hero->yaw);
        } else {
            u16 *id = D_L01_0028C0E0[anchor->group];
            Moby *next = 0;
            f32 best = 1000.0f;

            if (id != 0) {
                do {
                    Moby *moby = &D_002214F4[*id & 0x7FFF];

                    if (moby != anchor && (moby->class_id == 0x323 || moby->class_id == 0x2F6 || moby->class_id == 0x19C4)) {
                        vu0_q at = anchor->position.q;
                        vu0_q way = vu0_sub_xyz(moby->position.q, at);
                        vu0_q unit = unit_of(way);
                        vu0_q facing;
                        f32 ahead;

                        face(&facing, hero->yaw);
                        ahead = dot(unit, facing);
                        if (ahead > 0.0f) {
                            f32 score = vu0_read_x(length_x(way)) - ahead * 10.0f;

                            if (score < best) {
                                best = score;
                                next = moby;
                            }
                        }
                    }
                } while (*(s16 *)id++ >= 0);
            }
            if (next != 0) {
                vu0_q way = vu0_sub_xyz(next->position.q, anchor->position.q);

                turn_to(yaw, math_atan2_pal(vec_x(way), vec_y(way)));

            } else if (swing->kind == 1) {
                turn_to(yaw, swing->moby->yaw);
            } else {
                turn_to(yaw, hero->yaw);
            }
        }
    } else if (hero->state == 0x24) {
        if (swing->kind == 1) {
            turn_to(yaw, swing->moby->yaw);
        } else {
            turn_to(yaw, hero->yaw);
        }
    }
    face(&swing->direction, yaw[0]);
    swing->direction = vu0_set_z(swing->direction, vu0_const_x(0));
    swing->direction = vu0_set_w(swing->direction, vu0_w_bits(0));
    position = vu0_resize_at(&swing->direction, -follow[0]);
    position = vu0_add_z(position, vu0_load_x(follow[4]));
    camera->position = vu0_add_xyz(position, hero->position.q);
}
