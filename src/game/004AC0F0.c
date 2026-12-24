/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
} Player;

typedef struct {
    s16 kind;
    s32 owner;
    f32 x;
    f32 y;
    f32 angle;
    Moby *moby;
    s16 age;
} Mark;

typedef struct {
    s32 icon;
    u8 pad4[8];
    u8 flags;
    u8 padD[3];
} Kind;

typedef struct {
    u8 pad0[0x1C];
    s32 slots[64];
    u8 pad11C[0x124 - 0x11C];
    f32 centerX;
    f32 centerY;
    f32 left;
    u8 pad130[4];
    f32 top;
    u8 pad138[4];
    f32 angle;
    u8 pad140[8];
    s32 selected;
    u8 pad14C[4];
    f32 pulse;
    u8 pad154[0x170 - 0x154];
} View;

typedef struct {
    u8 pad0[0x31];
    u8 f31;
} Rules;

extern Mark D_00308460[];
extern View D_00308B80[];
extern Kind D_003D1848[];
extern f32 D_003D19D0[];
extern f32 D_003D19E8[];
extern Rules *D_0021DFF0;
extern s32 D_0021EDD4;
extern s32 D_0021DDB4;
extern u8 D_0021DE31;

extern s32 func_00505B20(void);
extern s32 func_00497810(u32);
extern Player *func_00510BE8(s32);
extern void func_004AAA58(f32 *, f32, f32);
extern s32 func_00504648(s32, f32 *, f32 *);
extern s32 func_00496B88(s32);
extern s32 func_004AACB0(f32 *, s32, f32, f32, f32, f32, f32);
extern s32 func_00512748(Player *);
extern s32 func_00504F68(s32, s32);
extern s32 func_004A9DE8(s32);
extern s32 func_00504238(s32, f32, f32);
extern s32 func_005058E0(s32, f32, f32);
extern s32 func_00505410(u32, f32);
extern s32 func_00505328(s32, s32);
extern s32 func_005054F8(s32, s32);
extern s32 func_00504B90(s32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453B58(f32, f32);
extern f32 func_004539F0(f32, f32);
extern s32 func_00498670(f32 *, s32, f32, s32);

/* The squared distance between two points on the ground plane. */
static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q d = vu0_sub_xyz(a, b), sum;

    d = vu0_set_z(d, vu0_const_x(0));
    sum = vu0_sum_xy(vu0_square(d));
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Draws one mark of the map in a widget slot: position, size, color, icon and angle; the selected one gets an arrow towards it. */
void func_004AC0F0(s32 index, s32 slot) {
    f32 point[2];
    f32 width, height, margin;
    s32 player = func_00505B20();
    f32 age = D_00308460[index].age / 30.0f;
    f32 size = D_003D19E8[func_00497810(player)] * (2.0f - age);
    Player *hero = func_00510BE8(player);
    s32 visible, color, flags, icon, kind;

    func_004AAA58(point, D_00308460[index].x, D_00308460[index].y);
    func_00504648(0x70001, &width, &height);
    margin = D_003D19D0[func_00496B88(player)] * 0.5f;
    visible = func_004AACB0(point, D_003D1848[D_00308460[index].kind].flags & 1, 0.0f, 0.0f, width, height, margin);
    if (D_0021EDD4 == 1 && D_00308460[index].kind == 0) {
        Player *local = func_00510BE8(player);

        if (D_0021DFF0->f31 != 1 && func_00512748(local) != D_00308460[index].owner && D_00308460[index].owner != 10) {
            if (D_0021DFF0->f31 == 0 || (D_0021DFF0->f31 == 2 && distance2_xy(D_00308460[index].moby->position, local->moby->position) > 400.0f)) {
                visible = 0;
            }
        }
    }
    if (visible != 0) {
        D_00308B80[player].slots[index] = slot;
        func_00504F68(slot * 8 + 0x70010, 1);
        color = func_004A9DE8(index);
        kind = D_00308460[index].kind;
        icon = D_003D1848[kind].icon;
        flags = D_003D1848[kind].flags;
        if (kind == 0 && D_00308460[index].moby != hero->moby) {
            if (D_0021EDD4 != 1) {
                flags &= 0xF7;
                icon = 0x7580;
            } else {
                size *= 0.75f;
            }
        }
        func_00504238(slot * 8 + 0x70010, point[0] + D_00308B80[player].left, point[1] + D_00308B80[player].top);
        func_005058E0(slot * 8 + 0x70010, size, size * 1.33333f);
        func_00505410(slot * 8 + 0x70010, age);
        func_00505328(slot * 8 + 0x70010, color);
        func_005054F8(slot * 8 + 0x70010, icon);
        if (flags & 8) {
            f32 angle = D_00308460[index].angle;

            if (D_0021DE31 != 0) {
                angle = -func_00453B58(D_00308B80[player].angle, angle);
            } else {
                angle = func_00453B10(D_00308B80[player].angle, angle);
            }
            func_00504B90(slot * 8 + 0x70010, angle);
        } else {
            func_00504B90(slot * 8 + 0x70010, 0.0f);
        }
        if (index == D_00308B80[player].selected && D_0021DDB4 != 4) {
            color = func_00498670(&D_00308B80[player].pulse, color, 0.07f, 0x80FFFFFF);
            func_00505328(slot * 8 + 0x70010, color);
            if (visible == 1) {
                vu0_q dir;
                f32 angle;

                dir = pcpyld_asm(0, vu0_xy_mixed(point[0] - D_00308B80[player].centerX, point[1] - D_00308B80[player].centerY));
                vu0_unit_xy(&dir);
                angle = func_00453B58(-func_004539F0(vec_x(dir), vec_y(dir)), 1.5707964f);
                dir = vu0_scale_xyz(dir, vu0_const_x(0x3CF5C28F));
                func_00504F68(0x7000E, 1);
                func_00504B90(0x7000E, angle);
                func_00504238(0x7000E, point[0] + D_00308B80[player].left + vec_x(dir), point[1] + D_00308B80[player].top + vec_y(dir));
            }
        }
    } else {
        D_00308B80[player].slots[index] = -1;
        func_00504F68(slot * 8 + 0x70010, 0);
    }
}
