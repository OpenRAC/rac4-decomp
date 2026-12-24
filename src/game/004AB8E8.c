/* cflags: @divpad -mvu0-use-vf0-vf1 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x;
    f32 y;
} Pair;

typedef struct {
    s32 kind;
    u8 pad4[0x14];
    s32 f18;
    u8 pad1C[0x100];
    Pair place;
    f32 half[2];
    u8 pad12C[0x10];
    f32 angle;
    f32 scale;
    f32 speed;
    u8 pad148[0x10];
    s32 selected;
    u8 pad15C[0x14];
} State;

typedef struct {
    f32 low;
    f32 high;
} Scale;

typedef struct {
    s16 f0;
    u8 pad2[6];
    f32 x;
    f32 y;
    u8 pad10[0xC];
} Slot;

typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 half_width;
    f32 half_height;
} Bounds;

typedef struct {
    f32 x;
    f32 y;
    u8 pad8[0x468];
} Heading;

typedef struct {
    u8 pad0[0x250];
    vu0_q velocity;
} Vehicle;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0xA0];
    vu0_q velocity;
    u8 pad160[0x2D94];
    Vehicle *vehicle;
} Player;

extern State D_00308B80[];
extern Slot D_00308460[];
extern Bounds D_00308B60;
extern Heading D_0022A010[];
extern const Scale D_003D1A00[];
extern s32 D_0021DE10;
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453B58(f32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern f32 func_00475AD0(f32 *, f32 *, f32, f32, f32, f32);
extern s32 func_00497810(s32);
extern s32 func_004AB190(s32);
extern void func_004AB8B0(f32 *, f32);
extern void func_00504648(s32, f32 *, f32 *);
extern s32 func_00505B20(void);
extern Player *func_00510BE8(s32);

/* The length of a vector in the xy plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The part of a whole that a value is. */
static __inline__ f32 part_of(f32 value, f32 whole) {
    return value / whole;
}

/* The x and y of a direction. */
static __inline__ f32 load_x(const Heading *p) {
    return vu0_load_f(&p->x);
}

static __inline__ f32 load_y(const Heading *p) {
    return vu0_load_f(&p->y);
}

/* Moves and scales the player's map: around the player, or so that every shown player fits on it. */
void func_004AB8E8(s32 snap) {
    s32 me = func_00505B20();
    Player *player = func_00510BE8(me);
    s32 zoom = func_00497810(me);
    f32 x, y, scale, angle;

    if (D_00308B80[me].selected == -1) {
        if (D_00308B80[me].kind == 2 && D_0021DE10 != 41 && D_0021DE10 != 61) {
            f32 speed = player->vehicle != 0 ? length_xy(player->vehicle->velocity) : length_xy(player->velocity);

            speed = part_of(speed, 0.120833337f);
            speed = speed > 1.0f ? 1.0f : speed;
            speed = speed < 0.0f ? 0.0f : speed;
            scale = func_004756D0(D_003D1A00[zoom].low, D_003D1A00[zoom].high, speed);
        } else {
            scale = D_003D1A00[zoom].low;
        }
        angle = func_00453B58(1.57079637f, func_004539F0(load_x(&D_0022A010[me]), load_y(&D_0022A010[me])));
        x = vec_x(player->pos);
        y = vec_y(player->pos);
    } else {
        f32 left = D_00308B60.x + D_00308B60.half_width;
        f32 right = D_00308B60.x - D_00308B60.half_width;
        f32 top = D_00308B60.y + D_00308B60.half_height;
        f32 bottom = D_00308B60.y - D_00308B60.half_height;
        f32 width, height;
        f32 window_width, window_height;
        s32 upright, window_upright;
        u8 turned;
        s32 i;

        angle = 0.0f;
        for (i = 0; i < 64; i++) {
            if (func_004AB190(i) || i == D_00308B80[me].f18) {
                right = D_00308460[i].x > right ? D_00308460[i].x : right;
                left = D_00308460[i].x < left ? D_00308460[i].x : left;
                bottom = D_00308460[i].y > bottom ? D_00308460[i].y : bottom;
                top = D_00308460[i].y < top ? D_00308460[i].y : top;
            }
        }
        width = right - left;
        height = bottom - top;
        width += 100.0f;
        height += 100.0f;
        height *= 1.33333f;
        x = (left + right) * 0.5f;
        y = (top + bottom) * 0.5f;
        func_00504648(0x70001, &window_width, &window_height);
        upright = width / height < 1.0f;
        window_upright = window_width / window_height < 1.0f;
        turned = upright ^ window_upright;
        if (turned) {
            f32 swap = width;

            angle = 1.57079637f;
            width = height;
            height = swap;
        }
        if (width / height > window_width / window_height) {
            scale = width / window_width;
        } else {
            scale = height / window_height;
        }
        scale = scale < D_003D1A00[zoom].low ? D_003D1A00[zoom].low : scale;
    }
    if (snap != 0) {
        D_00308B80[me].scale = scale;
        D_00308B80[me].place.x = x;
        D_00308B80[me].place.y = y;
        D_00308B80[me].angle = angle;
    } else {
        f32 step;

        if (D_00308B80[me].scale < scale) {
            func_00475AD0(&D_00308B80[me].scale, &D_00308B80[me].speed, scale, 0.5f, 0.5f, 5.0f);
        } else if (D_00308B80[me].scale > scale) {
            func_00475AD0(&D_00308B80[me].scale, &D_00308B80[me].speed, scale, 1.5f, 1.5f, 15.0f);
        }
        func_004AB8B0(&D_00308B80[me].place.x, x);
        func_004AB8B0(&D_00308B80[me].place.y, y);
        angle = func_00453B58(angle, D_00308B80[me].angle);
        step = 0.0f;
        func_004AB8B0(&step, angle);
        D_00308B80[me].angle = func_00453B10(D_00308B80[me].angle, step);
    }
    func_00504648(0x70001, &D_00308B80[me].half[0], &D_00308B80[me].half[1]);
    D_00308B80[me].half[0] *= 0.5f;
    D_00308B80[me].half[1] *= 0.5f;
}
