/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} MobyClass;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[8];
    s32 index[6];
    u8 pad28[0x308];
    s32 f330;
    f32 f334;
    f32 f338;
    f32 f33C;
    s32 f340;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *f24;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x3A];
    f32 scale;
    u8 pad74[0x38];
    Vars *vars;
    u8 padB0[0xE];
    u8 seen;
    u8 padBF[0x41];
} Moby;

typedef struct {
    vu0_q position;
    u8 pad10[0x10];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} View;

extern s32 D_0021DDB4;
extern s32 D_002224D0[2];
extern Moby *D_00222694;
extern View D_0022CCC0;

extern s32 func_0041B500(vu0_q, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 func_004534D0(s32 *);
extern void func_0046BDD0(void *);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern void func_00473A88(Moby *, s32, s32);
extern void func_0047B6A8(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void func_004E1A58(Moby *, s32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern s32 func_L00_005A00F8(void);
extern Moby *func_L01_0042D450(Moby *, vu0_q *, f32, f32, s32, f32, f32, f32, u8, u8, s16, s16, vu0_q *);
extern s32 func_L01_00524350(s32);
extern s32 func_L01_005243A8(s32);
extern s32 func_L01_00524428(s32);
extern s32 func_L01_00626740(s32, Moby *);
extern s32 func_L08_004B7170(Moby *);
extern void func_L08_004B7420(Moby *);
extern void func_L08_004B7DB8(Moby *, vu0_q *, vu0_q *, s32);
extern void func_L08_004B8018(Moby *);
extern s32 func_L08_004B8078(Moby *);
extern s32 func_L08_004B8130(Moby *);

/* Whether a state runs for the first time. */
static __inline__ s32 once(Moby *moby) {
    if ((moby->seen ^ 1) & 1) {
        moby->seen |= 1;
        return 1;
    }
    return 0;
}

static __inline__ vu0_q level(vu0_q lanes, f32 length) {
    f32 pair[2];

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

static __inline__ void set_level(vu0_q *v, vu0_q lanes, f32 length) {
    *v = vu0_set_xyz(*v, level(lanes, length));
}

static __inline__ void move_by(vu0_q *v, const vu0_q *by) {
    *v = vu0_add_xyz(*v, *by);
}

static __inline__ void raise(vu0_q *v, f32 z) {
    *v = vu0_add_z(*v, vu0_float_x(z));
}

static __inline__ void explode(vu0_q place, f32 size, f32 speed) {
    func_0041B500(place, size, 0, 25, 20, 20, 20, 45, 2, speed, speed, speed, 0, 1, 0, 0, 0, 0, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_002224D0);
}

static __inline__ s32 below(f32 z, f32 limit) {
    return z < limit;
}

/* Runs a hub with six blades through its states: it waits for its switches, sinks into the ground and throws debris off
 * every blade, or blows up its blades and hides. direction and point are read before they are set, as on the disc: only
 * their w is left. */
void func_L08_004B6818(Moby *moby) {
    Vars *vars = moby->vars;

    if (func_L08_004B7170(moby)) {
        return;
    }
    switch (moby->state) {
    case 1:
        if (once(moby)) {
            vars->f340 = 0;
        }
        if (func_L01_00626740(vars->f340, moby) == 0) {
            func_004E1F90(vars->f340, 4, moby);
        }
        if (func_L01_00524350(vars->f0) && func_L01_005243A8(vars->f0)) {
            func_00473A88(moby, 2, -1);
        }
        break;
    case 2:
        if (once(moby)) {
            func_L08_004B8018(moby);
        }
        if (func_L01_00524428(vars->f0)) {
            func_00473A88(moby, 9, -1);
        }
        break;
    case 3:
        if (once(moby)) {
            func_L08_004B8078(moby);
            vars->f340 = 0;
        }
        if (func_L01_00626740(vars->f340, moby) == 0) {
            func_004E1F90(vars->f340, 4, moby);
        }
        if (func_L01_00524350(vars->f4) && func_L01_005243A8(vars->f4)) {
            func_00473A88(moby, 4, -1);
        }
        break;
    case 4:
        if (once(moby)) {
            vars->f330 = 90;
            func_L08_004B8130(moby);
        }
        if (func_004534D0(&vars->f330)) {
            func_00473A88(moby, 8, -1);
        }
        break;
    case 5:
        if (once(moby)) {
            vars->f338 = 0.0f;
            vars->f334 = 0.00083333335f;
            explode(moby->position, 3.0f, vars->f338);
        }
        vars->f338 += vars->f334;
        moby->position = vu0_sub_z(moby->position, vu0_float_x(vars->f338));
        if ((u8)below(vec_z(moby->position), vars->f33C - 5.0f)) {
            vu0_q place;
            f32 length;
            s32 *slots;
            s32 i, j;

            place = moby->position;
            place = vu0_add_z(place, vu0_const_x(0x40A00000));
            func_L01_0042D450(moby, &place, 13.0f, 6.0f, 0, 0.0f, 1.5f, 10.0f, 0x7F, 0, 300, 350, 0);
            func_0041B500(place, 3.0f, 0, 25, 20, 20, 20, 45, 2, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_002224D0);
            slots = vars->index;
            for (i = 0; i < 6; i++) {
                s32 *slot = &slots[i];

                length = 10.0f;
                for (j = 0; j < 15; j++) {
                    Moby *part = &D_00222694[*slot];
                    f32 angle = func_00472690();
                    vu0_q direction;
                    vu0_q point;
                    s32 vf15;

                    /* On one line: GCC takes the angle's word once for two equal asm statements only if their line is the same. */
                    set_level(&direction, vu0_call_c60(angle, vf15), 1.0f); set_level(&point, vu0_call_c60(angle, vf15), part->scale / part->f24->scale * length);
                    move_by(&point, &part->position);
                    raise(&point, func_004725D8(-4.0f, 4.0f) * (part->scale / part->f24->scale));
                    func_L08_004B7DB8(part, &point, &direction, 5);
                }
            }
            D_0022CCC0.f20 = 0.2f;
            D_0022CCC0.f40 = 0.05f;
            D_0022CCC0.f28 = 100;
            D_0022CCC0.f48 = 100;
            D_0022CCC0.f2C = 0;
            func_00473A88(moby, 6, -1);
        }
        break;
    case 6:
        if (once(moby)) {
            vars->f330 = 90;
        }
        if (func_004534D0(&vars->f330)) {
            func_00473A88(moby, 7, -1);
        }
        break;
    case 7:
        if (once(moby)) {
            vars->f330 = 60;
        }
        if (func_004534D0(&vars->f330)) {
            func_00473A88(moby, 8, -1);
        }
        break;
    case 8:
        if (once(moby)) {
            s32 i;

            for (i = 0; i < 6; i++) {
                Moby *part = &D_00222694[vars->index[i]];

                func_0041B500(part->position, 3.0f, 0, 25, 20, 20, 20, 45, 2, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_002224D0);
                func_0047B6A8(part, 0x7FF, *(vu0_q *)D_002224D0, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
                func_004E1A58(moby, 1);
                if (D_0021DDB4 == 1 || func_L00_005A00F8()) {
                    func_004E1F90(4, 0x110, moby);
                } else {
                    func_004E1F90(4, 0, moby);
                }
                func_0046BDD0(part);
            }
            moby->f31 = 0;
            moby->f34 |= 1;
        }
        if (func_L01_00524428(vars->f4)) {
            func_00473A88(moby, 9, -1);
        }
        break;
    case 9:
        func_0046BDD0(moby);
        return;
    }
    func_L08_004B7420(moby);
}
