/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x68];
    s32 f68;
    u8 pad6C[0x1D4 - 0x6C];
    s32 f1D4;
    u8 pad1D8[0x310 - 0x1D8];
    vu0_q f310;
    s32 target;
    u8 pad324[0x338 - 0x324];
    s32 f338;
    u8 pad33C[0x6BC - 0x33C];
    struct Order *order;
    u8 pad6C0[4];
    u8 *f6C4;
    u8 pad6C8[0x6E0 - 0x6C8];
    vu0_q f6E0;
    vu0_q stand_point;
} Vars;
struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[2];
    vu0_q fC0;
};
typedef struct Order {
    s32 kind;
    Moby *moby;
    u8 pad8[0x14 - 8];
    s32 index;
} Order;
typedef struct {
    vu0_q rows[4];
    u8 pad40[0x40];
} Node;
typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2EC - 0xB0];
    Moby *f2EC;
    u8 pad2F0[0x2EF0 - 0x2F0];
    Moby *moby;
} Hero;
typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x100 - 0x20];
} Entry;

extern s32 current_level, game_frame_count;
extern Hero *current_hero;
extern Entry *moby_array;
extern Node *level_cuboids;
/* Returns entry `i` of the 256-byte table. */
static __inline__ Entry *entry(s32 i) { return &moby_array[i]; }

/* Returns `pos` moved along `dir` by `length`. */
static __inline__ vu0_q ahead(vu0_q pos, vu0_q dir, vu0_q length) {
    return vu0_add_xyz(pos, vu0_scale_xyz(dir, length));
}

/* The squared distance between two points on the ground. */
static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    a = vu0_sub_xyz(a, b);
    sum[0] = vu0_sum_xy(vu0_mul(a, a));
    return vu0_read_x(sum[0]);
}

/* Returns the point the bot heads for: ahead of the moby the hero rides, the place of its
   current order, a stored point, or a point ahead of the hero. With `chase` set, a recently seen
   point comes first. */
/* Returns the point the object should head for: ahead of a carried object, the target of its current order, its stored point, or a point ahead of the hero. */
vu0_q squad_bot_get_move_target(Moby *moby, s32 chase) {
    Vars *vars = moby->vars;
    Order *order;

    if (current_level == 1) {
        Moby *held = current_hero->f2EC;
        if (held && held->class_id == 0x2643) {
            vu0_q step = vu0_scale_xyz(held->fC0, vu0_const_x(0x40000000));
            return vu0_add_xyz(moby->pos, step);
        }
    }
    order = vars->order;
    if (order && order->kind != 8) {
        switch (order->kind) {
        case 6:
            return ((Entry *)((order->moby->vars->f68 * 256) + (s32)moby_array))->pos;
        case 7:
            return entry(order->moby->vars->f1D4)->pos;
        case 5:
            if (order->moby) {
                return order->moby->pos;
            }
        case 2:
            return order->moby->pos;
        case 10:
        default:
            if (order->index >= 0) {
                Node *node = (Node *)((order->index * 128) + (s32)level_cuboids);
                return ahead(node->rows[3], node->rows[0], vu0_const_x(0x40000000));
            }
            if (order->moby) {
                return order->moby->pos;
            }
        }
    }
    if (chase) {
        if (vars->target) {
            return vars->f310;
        }
        if (vars->f338 > 0 && game_frame_count - 300 < vars->f338) {
            return vars->f310;
        }
    }
    if (vars->f6C4 && vars->f6C4[0x67]) {
        return vars->f6E0;
    }
    if (distance2_xy(moby->pos, vars->stand_point) > 1.0f) {
        return vars->stand_point;
    }
    return ahead(current_hero->position, current_hero->moby->fC0, vu0_const_x(0x41200000));
}
