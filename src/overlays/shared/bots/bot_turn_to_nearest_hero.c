/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xA0 - 0x20];
    union { vu0_q fA0; struct { u8 padA0[0xC]; struct Vars *vars; } a; } u;
        u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} Moby;
typedef struct Pad {
    u8 pad0[0x56C];
    void (*send)(struct Pad *, u8 *, s32, s32);
    s32 f570;
    u8 packet[4];
    u8 f578;
    u8 pad579[2];
    u8 f57B;
} Pad;
typedef struct Vars {
    u8 pad0[0xE0];
    Moby *hero;
    Pad pad;
} Vars;

extern Moby *hero_pointers[10];
extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern void pad_process_input(void *, void *, s32);

/* The distance between two points on the ground plane. */
static __inline__ f32 distance_xy(vu0_q b, vu0_q a) {
    vu0_q saved[2];

    a = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(a, a)), saved));
}

static __inline__ s32 closer(vu0_q b, vu0_q a, f32 limit) {
    f32 distance = distance_xy(b, a);
    s32 result = 1;
    if (!(distance < limit)) {
        result = 0;
    }
    return (u8)result;
}

static __inline__ f32 heading(vu0_q to, vu0_q from) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Steers a pad of its own by the object nearest to the owner: which side it lies on and whether it is within reach; then sends the pad's bytes. */
void bot_turn_to_nearest_hero(Moby *moby) {
    Vars *vars;
    Moby *target, *nearest, *other;
    Pad *pad;
    f32 nearest_distance, turn_to_nearest;
    s32 i;

    nearest = 0;
nearest_distance = 0.0f;
    vars = moby->u.a.vars;
    target = vars->hero;
    pad = &vars->pad;
    for (i = 0; other = hero_pointers[i], i < 10; i++) {
        if (other && other != target) {
            if (!nearest || closer(target->u.fA0, other->u.fA0, nearest_distance)) {
                nearest = other;
                nearest_distance = distance_xy(target->u.fA0, nearest->u.fA0);
            }
        }
    }
    turn_to_nearest = 0.0f;
    if (nearest) {
        turn_to_nearest = angle_distance(moby->yaw, heading(nearest->u.fA0, moby->position));
    }
    if (nearest_distance <= 6.0f && nearest_distance >= 2.0f) {
        pad->f57B = 0x3C;
    }
    if (turn_to_nearest > 0.0f) {
        pad->f578 = 0;
    } else {
        pad->f578 = 0xFF;
    }
    if (!pad->packet[0]) {
        s32 count = (pad->packet[1] & 0xF) * 2 + 2;
        if (count > 20) {
            count = 20;
        }
        if (pad->send) {
            pad->send(pad, pad->packet, count, pad->f570);
        }
        pad_process_input(pad, pad->packet, count);
    }
}
