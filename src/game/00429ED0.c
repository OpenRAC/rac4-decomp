/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class;

typedef struct {
    vu0_q velocity;
    vu0_q spin;
    u8 pad20[0x2C];
    s32 owner;
    u8 *ground;
    u8 f54;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Class *f24;
    u8 pad28[8];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 flags;
    u8 pad36[0x3A];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
} Moby;

extern s32 D_00222010[2];
extern Moby *func_0046B930(s32, s32);
extern s32 func_00473DE0(Moby *, s32);
extern void func_00479580(Moby *, u32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern vu0_q func_004FE8D8(void *, f32, f32);
extern s32 func_00472560(s32);
extern void func_00473A88(Moby *, s32, s32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 func_00510D50(const vu0_q *, u8 **);
extern void func_004706F0(Moby *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The quaternion of a turn about an axis. */
static __inline__ vu0_q turn_about(vu0_q axis, f32 angle) {
    vu0_q lanes, half;
    s32 vf15;

    lanes = vu0_call_c60(angle * 0.5f, vf15);
    half = vu0_from_quad(lanes);
    return vu0_sub_y_w(vu0_scale_xyz(axis, half), vu0_clear(), half);
}

/* Moves a point up or down. */
static __inline__ void raise(vu0_q *point, f32 z) {
    *point = vu0_add_z(*point, vu0_lit_x(z));
}

/* Throws a small piece out of a point in a random direction, spinning about a random axis, and notes the ground piece it starts over. */
Moby *func_00429ED0(s32 owner, s32 shape, vu0_q position) {
    Moby *moby = func_0046B930(0x24EA, 0x80);

    if (moby != 0) {
        Vars *vars;
        vu0_q end;
        vu0_q axis;
        f32 speed;
        f32 x, y, z;

        func_00473DE0(moby, shape);
        moby->f30 = 0xFF;
        moby->f32 = 0x40;
        moby->f31 = 1;
        moby->flags = (moby->flags & ~5) | 0x100;
        moby->scale = moby->f24->f24 * 0.5f;
        func_00479580(moby, 0x80181010);
        vars = moby->vars;
        vars->owner = owner;
        speed = func_004725D8(0.016666668f, 0.050000004f);
        vars->velocity = func_004FE8D8(D_00222010, speed, func_00472690());
        z = func_004725D8(0.050000004f, 0.083333336f);
        vars->velocity = vu0_set_z(vars->velocity, vu0_float_x(z));
        moby->position = vu0_add_xyz(position, vu0_resize_at(&vars->velocity, 0.5f));
        x = func_004725D8(0.0f, 1.0f);
        y = func_004725D8(0.0f, 1.0f);
        z = func_004725D8(0.0f, 1.0f);
        axis = unit_of(vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z)));
        vars->spin = turn_about(axis, func_004725D8(0.052359883f, 0.20943953f));
        vars->f54 = func_00472560(2);
        vars->ground = 0;
        end = moby->position;
        raise(&end, -20.0f);
        func_00473A88(moby, 0, 0);
        if (func_00441088(&moby->position, &end, 2, 0, 0) == 0) {
            u8 *ground = 0;

            func_00510D50(&moby->position, &ground);
            if (ground != 0) {
                vars->ground = ground;
                func_00473A88(moby, 3, 1);
            }
        }
        func_004706F0(moby);
    }
    return moby;
}
