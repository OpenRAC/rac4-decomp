/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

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

extern void func_00479820(Moby *, Moby *, s32, s32);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern s32 func_004534D0(s32 *);
extern f32 func_00453B10(f32, f32);
extern f32 func_00472690(void);
extern void func_L08_004B7C78(Moby *, vu0_q *);
extern void func_L08_004B7DB8(Moby *, vu0_q *, vu0_q *, s32);
extern void func_L01_0059B5C0(Moby *, Joint *, s32, f32, f32);
extern Moby *D_00222694;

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
    arm->next = func_00453B10(arm->angle, step);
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
void func_L08_004B7420(Moby *moby) {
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
        Moby *part = &D_00222694[hub->index[i]];
        Blade *blade = part->vars;

        func_00479820(moby, part, i, 0);
        switch (part->state) {
        case 0:
            if (once(part)) {
                ((Arm *)((u8 *)hub + (i << 7)))->next = func_004725D8(0.0f, 6.2831855f);
                blade->speed = func_004725D8(15.0f, 30.0f) * 0.017453292f * 0.016666668f * blade->side;
            }
            turn((Arm *)((u8 *)hub + (i << 7)), blade->speed);
            break;
        case 1:
            if (once(part)) {
                blade->wait = func_00472590(0x1E, 0xB4);
                blade->step = func_004725D8(10.0f, 60.0f) * 0.017453292f * 0.00027777778f * blade->side;
            }
            if (func_004534D0(&blade->wait) != 0) {
                blade->speed += blade->step;
                if (blade->side > 0 ? blade->speed > 0.052359883f : blade->speed < -0.052359883f) {
                    blade->speed = blade->side * 0.052359883f;
                }
                turn((Arm *)((u8 *)hub + (i << 7)), blade->speed);
            }
            break;
        case 2:
            if (once(part)) {
                blade->speed = blade->side * 0.052359883f;
            }
            turn((Arm *)((u8 *)hub + (i << 7)), blade->speed);
            break;
        case 3:
            if (once(part)) {
                blade->step = func_004725D8(10.0f, 60.0f) * 0.017453292f * 0.00027777778f * blade->side;
                blade->spark = 0x78;
            }
            blade->speed += blade->step;
            if (blade->side > 0 ? blade->speed > 0.15707964f : blade->speed < -0.15707964f) {
                blade->speed = blade->side * 0.15707964f;
            }
            turn((Arm *)((u8 *)hub + (i << 7)), blade->speed);
            if (func_004534D0(&blade->spark) == 0) {
                if (func_004725D8(0.0f, 1.0f) < 0.05f) {
                    f32 angle = func_00472690();
                    vu0_q direction;
                    vu0_q point;

                    set_level(&direction, angle, 1.0f);
                    set_level(&point, angle, part->scale / part->f24->scale * 10.0f);
                    move_by(&point, &part->position);
                    raise(&point, func_004725D8(-4.0f, 4.0f) * (part->scale / part->f24->scale));
                    func_L08_004B7C78(part, &point);
                    func_L08_004B7DB8(part, &point, &direction, func_00472590(0xA, 0x14));
                }
            }
            break;
        case 4:
            if (once(part)) {
                blade->wait = func_00472590(0x1E, 0xB4);
                blade->step = func_004725D8(10.0f, 60.0f) * 0.017453292f * 0.00027777778f * blade->side;
            }
            if (func_004534D0(&blade->wait) != 0) {
                blade->speed -= blade->step;
                if (blade->side > 0 ? blade->speed < 0.0043633236f : blade->speed > -0.0043633236f) {
                    blade->speed = blade->side * 0.0043633236f;
                }
                turn((Arm *)((u8 *)hub + (i << 7)), blade->speed);
                if (func_004725D8(0.0f, 1.0f) < 0.01f) {
                    f32 angle = func_00472690();
                    vu0_q direction;
                    vu0_q point;

                    set_level(&direction, angle, 1.0f);
                    set_level(&point, angle, part->scale / part->f24->scale * 10.0f);
                    move_by(&point, &part->position);
                    raise(&point, func_004725D8(-4.0f, 4.0f) * (part->scale / part->f24->scale));
                    func_L08_004B7C78(part, &point);
                    func_L08_004B7DB8(part, &point, &direction, func_00472590(3, 5));
                }
            } else {
                turn((Arm *)((u8 *)hub + (i << 7)), blade->speed);
            }
            break;
        }
        func_L01_0059B5C0(moby, &hub->joints[i], i, 1.0f, 1.0f);
    }
}
