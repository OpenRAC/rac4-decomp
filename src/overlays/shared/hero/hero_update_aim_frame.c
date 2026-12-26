/* cflags: -mno-split-addresses -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    u8 frames;
} AnimSequence;

typedef struct {
    AnimSequence *sequence;
    f32 frame;
    s32 f08;
    s16 speed;
} AnimLayer;

typedef struct {
    u8 pad00[0xC0];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x390 - 0x20];
    vu0_q basis[3];
} Vehicle;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q position;
    vu0_q angle;
    u8 pad00C0[0x4BC - 0xC0];
    f32 yaw;
    f32 pitch;
    u8 pad04C4[0x510 - 0x4C4];
    f32 yaw_offset;
    u8 pad0514[4];
    Vehicle *target;
    u8 pad051C[0x590 - 0x51C];
    vu0_q aim[3];
    vu0_q aim_forward;
    union {
        vu0_q q;
        f32 f[4];
    } aim_angle;
    u8 pad05E0[0x5F4 - 0x5E0];
    s16 strafe_timer;
    u8 pad05F6[0x644 - 0x5F6];
    s16 anim_speed;
    u8 pad0646[0x7E8 - 0x646];
    AnimLayer *layers[2];
    u8 pad07F0[4];
    s32 layers_finished;
    u8 pad07F8[0x918 - 0x7F8];
    f32 f918;
    u8 pad091C[0x9C8 - 0x91C];
    f32 f9C8;
    u8 pad09CC[0x1174 - 0x9CC];
    f32 f1174;
    u8 pad1178[0x1224 - 0x1178];
    f32 f1224;
    u8 pad1228[0x1AE0 - 0x1228];
    s32 view;
    u8 pad1AE4[0x2318 - 0x1AE4];
    s32 weapon_id;
    u8 pad231C[0x25CC - 0x231C];
    s32 movement_state;
    u8 pad25D0[4];
    s32 state;
    u8 pad25D8[0x2658 - 0x25D8];
    u8 f2658;
    u8 gravity_mode;
    u8 is_firing;
    u8 pad265B[0x266D - 0x265B];
    u8 riding;
    u8 pad266E[0x2CE0 - 0x266E];
    vu0_q camera_angle;
    vu0_q camera_basis[3];
    u8 pad2D20[0x2EF0 - 0x2D20];
    Moby *moby;
    u8 pad2EF4[0x2EFC - 0x2EF4];
    Vehicle *vehicle;
    s32 pad;
} Hero;

extern s32 hero_current_weapon_has_ammo(Hero *);
extern void hero_cancel_weapon_action(Hero *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 func_00515718(Hero *);
extern void moby_fade_out_anim_layer(Moby *, AnimLayer *, s32);
extern u8 D_0021DE3A[];

static __inline__ void euler_basis(Hero *hero, const f32 *angle) {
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
    hero->aim[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    hero->aim[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    hero->aim[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ void turn(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    *out = *v;
    *out = vu0_turn(*out, m);
}

static __inline__ void set_forward(vu0_q *v) {
    vu0_q r;
    __asm__("qmtc2 $0, %0" : "=j"(r));
    *v = r;
    *v = vu0_set_x(*v, vu0_const_x(0x3F800000));
}

static __inline__ f32 heading(vu0_q from, vu0_q to) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}


typedef struct {
    vu0_q rows[3];
} Basis;

/* Sets a vector to the forward direction (1, 0, 0). first is the row stored just before it. */
static __inline__ void set_forward_after(vu0_q *v, vu0_q first) {
    vu0_q zero, x;

    x = vu0_const_x(0x3F800000);
    __asm__("qmtc2 $0, %0" : "=j"(zero) : "j"(first)); /* FAKEMATCH: first is a stand-in operand that the text does not name; without it sched2 puts the zero in front of the load of the row. */
    *v = zero;
    *v = vu0_set_x(*v, x);
}

/* Runs the hero's held-item animation layers, then sets up the frame he aims with: from the target or the stick in
 * state 15, from the vehicle or the camera in first person, otherwise from his model. */
void hero_update_aim_frame(Hero *hero) {
    s32 i;
    f32 twist;

    if (hero->is_firing != 0 && hero->f2658 != 0 && hero_current_weapon_has_ammo(hero) == 0) {
        hero_cancel_weapon_action(hero);
    }
    if (hero->weapon_id == 2 && hero->is_firing != 0 && D_0021DE3A[0] != 0) {
        hero->f1174 = 0.2617994f;
        hero->f1224 = 1.3089969f;
    }
    for (i = 0; i < 2; i++) {
        if (hero->layers[i] == 0) {
            continue;
        }
        if (hero->layers_finished != 0) {
            moby_fade_out_anim_layer(hero->moby, hero->layers[i], 0);
            hero->layers[i] = 0;
            hero->layers_finished = 0;
            return;
        }
        if (hero->layers[i]->sequence == 0 ||
            (hero->layers[i]->frame == (f32)(hero->layers[i]->sequence->frames - 1) && hero->f2658 == 0)) {
            hero->layers_finished = 1;
            hero->layers[i]->f08 = 0;
            hero->is_firing = 0;
            hero->f2658 = 0;
            return;
        }
        hero->layers[i]->speed = hero->anim_speed;
    }
    if (hero->state == 0xF) {
        if (hero->target != 0) {
            hero->aim_angle.q = hero->angle;
            hero->aim_angle.f[2] = heading(hero->position, hero->target->position);
            hero->aim_angle.f[1] = -hero->pitch;
        } else {
            hero->aim_angle.q = hero->angle;
            hero->aim_angle.f[2] = angle_add(hero->yaw, hero->yaw_offset);
            hero->aim_angle.f[1] = -hero->pitch;
        }
        do {
        } while (0);
        euler_basis(hero, hero->aim_angle.f);
        set_forward(&hero->aim_forward);
        turn(&hero->aim_forward, &hero->aim_forward, hero->aim);
        return;
    }
    twist = 0.0f;
    if ((hero->strafe_timer == 0 && (hero->view != 1 || pad_pressed_within(0x28, 2, 0, hero->pad) == 0 ||
                             func_00515718(hero) == 1 || func_00515718(hero) == 0xF)) ||
        hero->movement_state == 0x10) {
        twist = angle_add(hero->f9C8, hero->f918);
    }
    if (hero->view < 3) {
        if (hero->view > 0) {
        if (hero->riding != 0) {
            Vehicle *vehicle = hero->vehicle;

            hero->aim[0] = vehicle->basis[0];
            hero->aim[1] = vehicle->basis[1];
            hero->aim[2] = vehicle->basis[2];
            hero->aim_forward = vehicle->basis[0];
            hero->aim_angle.q = vehicle->position;
        } else {
            hero->aim[0] = hero->camera_basis[0];
            hero->aim[1] = hero->camera_basis[1];
            hero->aim[2] = hero->camera_basis[2];
            hero->aim_forward = hero->camera_basis[0];
            hero->aim_angle.q = hero->camera_angle;
        }
        return;
        }
    }
    {
        Moby *moby = hero->moby;
        vu0_q first = moby->basis[0];

        hero->aim[0] = first;
        hero->aim[1] = moby->basis[1];
        hero->aim[2] = moby->basis[2];
        set_forward_after(&hero->aim_forward, first);
        turn(&hero->aim_forward, &hero->aim_forward, hero->aim);
        hero->aim_angle.q = hero->angle;
        if (hero->gravity_mode == 0) {
            hero->aim_angle.f[2] = angle_add(hero->aim_angle.f[2], twist);
        }
    }
}
