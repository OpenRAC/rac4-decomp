/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_08.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} MobyClass;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *f24;
    u8 pad28[0x70 - 0x28];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    void *vars;
    u8 padB0[0xBE - 0xB0];
    u8 seen;
    u8 padBF[0x100 - 0xBF];
} Moby;

typedef struct {
    s32 side;
    f32 speed;
    f32 step;
    s32 wait;
    s32 spark;
} Blade;

typedef struct {
    u8 pad00[0x80];
} Joint;

typedef struct {
    u8 pad00[0x10];
    s32 index[6];
    u8 pad28[0x30 - 0x28];
    Joint joints[6];
} Hub;

typedef struct {
    u8 pad00[0x78];
    f32 angle;
    u8 pad7C[0x98 - 0x7C];
    f32 next;
} Arm;

extern void moby_attach_to_joint(Moby *, Moby *, s32, s32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern s32 func_00453CE8(s32 *);
extern f32 func_00454328(f32, f32);
extern f32 func_00472F70(void);
extern void func_L08_004B9808(Moby *, vu0_q *);
extern void func_L08_004B9948(Moby *, vu0_q *, vu0_q *, s32);
extern void joint_layer_update(Moby *, Joint *, s32, f32, f32);
extern Moby *moby_list;

static __inline__ s32 once(Moby *moby) {
    if ((moby->seen ^ 1) & 1) {
        moby->seen |= 1;
        return 1;
    }
    return 0;
}

static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

static __inline__ void turn(Arm *arm, f32 step) {
    arm->next = func_00454328(arm->angle, step);
}

static __inline__ void set_level(vu0_q *v, f32 angle, f32 length) {
    *v = vu0_set_xyz(*v, at_angle(angle, length));
}

static __inline__ void move_by(vu0_q *v, const vu0_q *by) {
    *v = vu0_add_xyz(*v, *by);
}

static __inline__ void raise(vu0_q *v, f32 z) {
    *v = vu0_add_z(*v, vu0_float_x(z));
}

/* Turns the six blades of a hub, each by its own state: at a random pace, speeding up, at full speed, racing with sparks, or
 * slowing down with fewer sparks. direction and point are read before they are set, as on the disc, in both of their blocks:
 * only their w is left. */
void blade_hub_blades_update(Moby *moby) {
    Hub *hub;
    s32 i;

    if (moby->state >= 8) {
        return;
    }
    hub = moby->vars;
    if (hub == 0) {
        return;
    }
    for (i = 0; i < 6; i++) {
        Moby *part = &moby_list[hub->index[i]];
        Blade *blade = part->vars;

        moby_attach_to_joint(moby, part, i, 0);
        switch (part->state) {
        case 0:
            if (once(part)) {
                ((Arm *)((u8 *)hub + (i << 7)))->next = func_00472EB8(0.0f, 6.2831855f);
                blade->speed = func_00472EB8(15.0f, 30.0f) * 0.017453292f * 0.020000001f * blade->side;
            }
            turn((Arm *)((u8 *)hub + (i << 7)), blade->speed);
            break;
        case 1:
            if (once(part)) {
                blade->wait = (func_00472E70(0x1E, 0xB4) * 5 + 2) / 6;
                blade->step = func_00472EB8(10.0f, 60.0f) * 0.017453292f * 0.00040000002f * blade->side;
            }
            if (func_00453CE8(&blade->wait) != 0) {
                blade->speed += blade->step;
                if (blade->side > 0 ? blade->speed > 0.06283186f : blade->speed < -0.06283186f) {
                    blade->speed = blade->side * 0.06283186f;
                }
                turn((Arm *)((u8 *)hub + (i << 7)), blade->speed);
            }
            break;
        case 2:
            if (once(part)) {
                blade->speed = blade->side * 0.06283186f;
            }
            turn((Arm *)((u8 *)hub + (i << 7)), blade->speed);
            break;
        case 3:
            if (once(part)) {
                blade->step = func_00472EB8(10.0f, 60.0f) * 0.017453292f * 0.00040000002f * blade->side;
                blade->spark = 0x64;
            }
            blade->speed += blade->step;
            if (blade->side > 0 ? blade->speed > 0.18849558f : blade->speed < -0.18849558f) {
                blade->speed = blade->side * 0.18849558f;
            }
            turn((Arm *)((u8 *)hub + (i << 7)), blade->speed);
            if (func_00453CE8(&blade->spark) == 0) {
                if (func_00472EB8(0.0f, 1.0f) < 0.05f) {
                    f32 angle = func_00472F70();
                    vu0_q direction;
                    vu0_q point;

                    set_level(&direction, angle, 1.0f);
                    set_level(&point, angle, part->scale / part->f24->scale * 10.0f);
                    move_by(&point, &part->position);
                    raise(&point, func_00472EB8(-4.0f, 4.0f) * (part->scale / part->f24->scale));
                    func_L08_004B9808(part, &point);
                    func_L08_004B9948(part, &point, &direction, func_00472E70(0xA, 0x14));
                }
            }
            break;
        case 4:
            if (once(part)) {
                blade->wait = (func_00472E70(0x1E, 0xB4) * 5 + 2) / 6;
                blade->step = func_00472EB8(10.0f, 60.0f) * 0.017453292f * 0.00040000002f * blade->side;
            }
            if (func_00453CE8(&blade->wait) != 0) {
                blade->speed -= blade->step;
                if (blade->side > 0 ? blade->speed < 0.005235988f : blade->speed > -0.005235988f) {
                    blade->speed = blade->side * 0.005235988f;
                }
                turn((Arm *)((u8 *)hub + (i << 7)), blade->speed);
                if (func_00472EB8(0.0f, 1.0f) < 0.01f) {
                    f32 angle = func_00472F70();
                    vu0_q direction;
                    vu0_q point;

                    set_level(&direction, angle, 1.0f);
                    set_level(&point, angle, part->scale / part->f24->scale * 10.0f);
                    move_by(&point, &part->position);
                    raise(&point, func_00472EB8(-4.0f, 4.0f) * (part->scale / part->f24->scale));
                    func_L08_004B9808(part, &point);
                    func_L08_004B9948(part, &point, &direction, func_00472E70(3, 5));
                }
            } else {
                turn((Arm *)((u8 *)hub + (i << 7)), blade->speed);
            }
            break;
        }
        joint_layer_update(moby, &hub->joints[i], i, 1.0f, 1.0f);
    }
}
