/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby {
    u8 pad00[0x20];
    s16 f20;
    u8 pad22[0x34 - 0x22];
    u16 f34;
    u8 pad36[0x86 - 0x36];
    s16 f86;
    u8 pad88[0xA8 - 0x88];
    void (*fA8)(struct Moby *);
    u8 padAC[0xBC - 0xAC];
    s16 fBC;
} Moby;

typedef struct {
    u8 pad00[0x50];
    Moby *f50;
    u8 pad54[0x80 - 0x54];
    vu0_q f80;
    u8 pad90[0x470 - 0x90];
} View;

typedef struct {
    u8 pad000[0x1A0];
    s32 held;
} Pad;

typedef struct {
    u8 pad00[0xBA];
    u16 fBA;
} Packet;

typedef struct {
    s32 f0;
    Packet *f4;
} Link;

typedef struct {
    u8 pad0000[0x20];
    vu0_q f20;
    u8 pad0030[0x10];
    vu0_q f40;
    u8 pad0050[0xA0 - 0x50];
    vu0_q fA0;
    u8 pad00B0[0x370 - 0xB0];
    s32 f370;
    u8 pad0374[0x402 - 0x374];
    s16 f402;
    u8 pad0404[0x5F4 - 0x404];
    s16 f5F4;
    u8 pad05F6[0x634 - 0x5F6];
    Moby *f634;
    u8 pad0638[0x18D0 - 0x638];
    vu0_q f18D0[3];
    vu0_q f1900[4];
    vu0_q f1940;
    vu0_q f1950;
    u8 pad1960[0x10];
    vu0_q f1970[3];
    vu0_q f19A0;
    f32 f19B0;
    u8 pad19B4[0x19D0 - 0x19B4];
    f32 f19D0;
    u8 pad19D4[0x1A28 - 0x19D4];
    f32 f1A28;
    u8 pad1A2C[4];
    vu0_q f1A30;
    u8 pad1A40[0x10];
    u16 f1A50;
    u16 f1A52;
    u8 pad1A54[4];
    s32 f1A58;
    vu0_q *f1A5C;
    vu0_q f1A60;
    u8 pad1A70[0x10];
    vu0_q f1A80;
    f32 f1A90;
    f32 f1A94;
    u8 pad1A98[0x1AD8 - 0x1A98];
    s32 f1AD8;
    s32 f1ADC;
    s32 f1AE0;
    u8 pad1AE4[8];
    s32 f1AEC;
    u8 pad1AF0[0xC];
    f32 f1AFC;
    u8 pad1B00[0x22F0 - 0x1B00];
    Moby *f22F0;
    Moby *f22F4;
    u8 pad22F8[0x2318 - 0x22F8];
    s32 f2318;
    u8 pad231C[0x25C4 - 0x231C];
    f32 f25C4;
    u8 pad25C8[4];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[0x2662 - 0x25D8];
    u8 f2662;
    u8 pad2663[0x266D - 0x2663];
    u8 f266D;
    u8 pad266E[0x2CE0 - 0x266E];
    f32 f2CE0[4];
    vu0_q f2CF0[3];
    u8 pad2D20[0x2ECE - 0x2D20];
    u8 f2ECE;
    u8 pad2ECF;
    u8 f2ED0;
    u8 pad2ED1[5];
    u8 f2ED6;
    u8 pad2ED7[0x2EFC - 0x2ED7];
    View *f2EFC;
    Pad *f2F00;
    u8 pad2F04[0xC];
    s32 f2F10;
    u16 f2F14;
    u8 pad2F16[0x2F28 - 0x2F16];
    Link *f2F28;
} Player;

typedef struct {
    u8 pad00[0xA8];
    u8 fA8[8];
} Options;

typedef struct {
    vu0_q place;
    vu0_q angle;
} Pose;

extern Options D_00171DB8;
extern s32 control_layout[];
extern s32 D_0021DE3C;
extern f32 seconds_per_frame;
extern u8 D_0021DEC2;
extern s32 is_multiplayer;
extern f32 D_0022145C;
extern s32 D_00223220[2];
extern View D_00230380[];
extern Pose D_L00_004CF1B0;
extern Pose D_L00_004CF1D0;

extern s32 func_004913B8(s32, s32);
extern void func_005268D8(Player *, s32);
extern void copy_aligned(void *, const void *, u32);
extern s32 func_00526388(Player *);
extern void func_00526448(Player *);
extern f32 func_00476080(f32 *, f32, f32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern f32 func_00454208(f32, f32);
extern Moby *func_0054A290__pal(s32, s32);
extern void func_L00_005C2F40(void *);
extern void func_L00_005C2F50(void *);
extern void camera_first_person_update(void *, Pad *, vu0_q *, vu0_q *, vu0_q *, s32, s32, f32);
extern void hero_held_weapon_update(Player *, Moby *, Pose *);

/* Whether the player aims: by his state or by one of two flags. */
static __inline__ s32 is_aiming(Player *p) {
    s32 aiming = 0;

    if (p->f25CC == 1 || p->f25CC == 0x1D || p->f2ECE != 0 || p->f2ED0 != 0)
        aiming = 1;
    return (u8)aiming;
}

/* The held buttons of a mask; none in state 0x31. */
static __inline__ s32 held(Player *p, s32 mask) {
    s32 buttons = p->f2F00->held & mask;

    if (p->f25CC == 0x31)
        buttons = 0;
    return buttons;
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Stores the axes of a view and the matrix that turns back. */
static __inline__ void place_view(Player *p, vu0_q *axes, vu0_q top, vu0_q side, vu0_q forward) {
    vu0_q m[4];
    vu0_q ab, cd, ab2, cd2;

    axes[0] = top;
    axes[1] = side;
    axes[2] = forward;
    m[3] = vu0_copy(vu0_unit_r());
    m[2] = vu0_rotate_lanes(m[3]);
    m[1] = vu0_rotate_lanes(m[2]);
    m[0] = vu0_rotate_lanes(m[1]);
    m[0] = axes[0];
    m[1] = axes[1];
    m[2] = axes[2];
    m[3] = vu0_unit_r();
    cd = vu0_low_pair(m[3], m[2]);
    ab = vu0_low_pair(m[1], m[0]);
    cd2 = vu0_high_pair(m[3], m[2]);
    ab2 = vu0_high_pair(m[1], m[0]);
    m[0] = vu0_lower_pair(cd, ab);
    m[1] = vu0_upper_pair(cd, ab);
    m[2] = vu0_lower_pair(cd2, ab2);
    m[3] = vu0_upper_pair(cd2, ab2);
    copy_aligned(p->f1900, m, 0x30);
}

/* Sets the rows of the player's view from three angles. */
static __inline__ void euler_view(Player *p, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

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
    p->f1970[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    p->f1970[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    p->f1970[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* The length of a vector on the ground. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Whether a point lies lower than a height. */
static __inline__ s32 is_below(vu0_q v, f32 z) {
    s32 below = 1;

    if (!(vec_z(v) < z))
        below = 0;
    return (u8)below;
}

/* Takes an object off the screen and tells it so. */
static __inline__ void hide(Moby *moby) {
    moby->f34 |= 0x41;
    if (moby->fA8 != 0)
        moby->fA8(moby);
}

/* Runs the player's view camera. A player of this machine applies and sends his choice of camera, another one takes
 * it from his messages. In a view it then steers the camera and places what he holds, and it enters or leaves the
 * view. */
void func_L00_006D2828(Player *p) {
    s32 before = p->f1AE0;
    Moby *second;
    s32 buttons;

    if (p->f266D != 0) {
        if (p->f25CC == 0x76) {
            if (D_00171DB8.fA8[p->f2F10] != 0) {
                D_00171DB8.fA8[p->f2F10] = 0;
                func_005268D8(p, 0);
                if (p->f2F28 != 0) {
                    if (p->f2F28->f4 != 0)
                        p->f2F28->f4->fBA = 0;
                }
            }
        } else if (control_layout[p->f2F10] != D_00171DB8.fA8[p->f2F10] && p->f25D4 != 0x14 && p->f25CC != 0x7A &&
                   p->f25CC != 1 && p->f25CC != 0x1D) {
            D_00171DB8.fA8[p->f2F10] = control_layout[p->f2F10];
            func_005268D8(p, control_layout[p->f2F10]);
            if (p->f2F28 != 0) {
                if (p->f2F28->f4 != 0)
                    p->f2F28->f4->fBA = control_layout[p->f2F10];
            }
        }
    } else if (D_00171DB8.fA8[p->f2F10] != p->f2F28->f4->fBA) {
        control_layout[p->f2F10] = p->f2F28->f4->fBA;
        D_00171DB8.fA8[p->f2F10] = control_layout[p->f2F10];
        func_005268D8(p, control_layout[p->f2F10]);
    }
    p->f1A50 &= ~8;
    if (p->f1AE0 != 0) {
        buttons = held(p, func_004913B8(4, p->f2F10));
        if (buttons != 0 && p->f1AE0 == 1 && is_aiming(p)) {
            func_005268D8(p, 2);
            p->f1A50 |= 8;
        } else if (buttons == 0 && p->f1AE0 == 2 && D_00171DB8.fA8[p->f2F10] == 1) {
            func_005268D8(p, 1);
        }
    }
    if (p->f266D != 0) {
        vu0_q up = p->f20;
        vu0_q forward = unit_of(p->f2EFC->f80);
        vu0_q side = unit_of(cross(forward, up));
        vu0_q top = unit_of(cross(side, forward));

        place_view(p, p->f18D0, top, side, forward);
    }
    if (p->f25CC == 0x31)
        return;
    if (func_00526388(p) ||
        (is_aiming(p) && ((p->f2662 != 0 && p->f266D != 0) || (p->f266D == 0 && p->f370 >= 9)))) {
        if (p->f1AE0 == 0) {
            p->f1AE0 = D_00171DB8.fA8[p->f2F10] != 0 ? D_00171DB8.fA8[p->f2F10] : 2;
            p->f1AD8 = 0;
            p->f1ADC = 0;
            p->f1AEC = 0;
        }
    } else if (!is_aiming(p) && p->f1AE0 != 0) {
        p->f1AE0 = D_00171DB8.fA8[p->f2F10];
        if (p->f25CC != 0x99 && D_0021DE3C != 2 && p->f2ED6 == 0) {
            p->f634->f34 &= ~1;
            p->f2662 = 0;
        }
    }
    if (p->f1AE0 != 0) {
        if (p->f266D != 0) {
            f32 speed = 1.0f;
            f32 degrees;
            s32 choice;

            if (p->f25D4 == 0x14)
                speed = 2.5f;
            p->f1A52 = p->f2F14;
            if (((f32 *)&p->f40)[2] > 0.99999f || p->f25CC == 0x2B || p->f25CC == 0x2C)
                func_L00_005C2F50(p->f1970);
            else
                func_L00_005C2F40(p->f1970);
            choice = control_layout[p->f2F10];
            if (choice == 0 && is_aiming(p))
                p->f1A50 |= 8;
            degrees = -70.0f;
            if (p->f25D4 == 3)
                degrees = -45.0f;
            else if (p->f25D4 == 0x14 || p->f25CC == 0x7A)
                degrees = 10.0f;
            degrees *= 0.017453292f;
            if (p->f1A28 != degrees)
                func_00476080(&p->f1A28, degrees, seconds_per_frame * 2.0943952f * p->f25C4);
            {
                vu0_q point = vu0_scale_xyz(p->f18D0[2], vu0_const_x(0x3F333333));

                point = vu0_add_xyz(point, p->fA0);
                camera_first_person_update(p->f1970, p->f2F00, &p->f1950, &p->f1940, &point, choice, p->f402 != 0, speed);
            }
            {
                f32 low = D_0022145C + 0.3f;

                if (is_below(p->f19A0, low))
                    p->f19A0 = vu0_set_z(p->f19A0, vu0_float_x(low));
            }
            func_00526448(p);
        } else {
            func_00526448(p);
            copy_aligned(p->f1970, p->f2CF0, 0x30);
            p->f19D0 = p->f2CE0[1];
            p->f19B0 = p->f2CE0[2];
            p->f1A60 = func_004FF8C0(D_00223220, 1.0f, p->f2CE0[2], -p->f2CE0[1]);
            if (((f32 *)&p->f40)[2] > 0.99999f || p->f25CC == 0x2B || p->f25CC == 0x2C)
                p->f1A50 |= 2;
            else
                p->f1A50 &= ~2;
            if (p->f1A58 != 0 && !(p->f1A50 & 2)) {
                vu0_q way = vu0_turn(p->f1A60, p->f1A5C);

                p->f19B0 = func_00454208(vec_x(way), vec_y(way));
                p->f19D0 = -func_00454208(length_xy(way), vec_z(way));
            }
            p->f1A80 = vu0_resize_at(p->f1970, p->f1A90);
            p->f1A80 = vu0_add_xyz(p->f1A80, p->f1950);
        }
        if (D_00171DB8.fA8[p->f2F10] != 0 &&
            (p->f1AE0 == 2 || (p->f2318 != 1 && p->f2318 != 15 && p->f2318 != 14)))
            p->f5F4 = p->f25C4 + 1.0f;
        else
            p->f5F4 = 0;
    } else {
        p->f19D0 = p->f2CE0[1];
        p->f19B0 = p->f2CE0[2];
        euler_view(p, p->f2CE0);
        p->f1A60 = p->f1970[0];
        p->f19A0 = vu0_resize_at(&p->f40, p->f1AFC);
        p->f19A0 = vu0_add_xyz(p->f19A0, p->fA0);
        if (D_00171DB8.fA8[p->f2F10] == 1) {
            vu0_q offset = vu0_resize_at(&p->f1A30, p->f1A94);

            p->f19A0 = vu0_add_xyz(p->f19A0, vu0_turn(offset, p->f1970));
        }
    }
    if (is_multiplayer != 1) {
        if ((before == 2 || p->f25CC == 1 || p->f25CC == 0x1D) && p->f266D != 0) {
            if (D_00230380[p->f2F10].f50->f86 == 0x13 || D_00230380[p->f2F10].f50->f86 == 0x17) {
                if (p->f22F0 != 0)
                    hide(p->f22F0);
                if (p->f22F4 != 0)
                    hide(p->f22F4);
            } else {
                hero_held_weapon_update(p, p->f22F0, 0);
                second = p->f22F4;
                if (second != 0 && second->fBC == func_0054A290__pal(2, 0)->f20) {
                    if (D_0021DEC2 != 0)
                        hero_held_weapon_update(p, second, &D_L00_004CF1D0);
                    else
                        hero_held_weapon_update(p, second, &D_L00_004CF1B0);
                }
            }
        }
    } else if ((before == 2 || p->f25CC == 1 || p->f25CC == 0x1D) && p->f266D != 0) {
        hero_held_weapon_update(p, p->f22F0, 0);
        second = p->f22F4;
        if (second != 0 && second->fBC == func_0054A290__pal(2, 0)->f20) {
            if (D_0021DEC2 != 0)
                hero_held_weapon_update(p, second, &D_L00_004CF1D0);
            else
                hero_held_weapon_update(p, second, &D_L00_004CF1B0);
        }
    }
}
