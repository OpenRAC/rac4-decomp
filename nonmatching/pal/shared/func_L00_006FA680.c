/* cflags: @stackargs @divpad -ffast-math -mvu0-use-vf0-vf3 */
/* PAL near miss. BYTES 19/956 (5 words differ).
 * Check: python3 tools/check_func.py --version pal func_L00_006FA680 nonmatching/pal/shared/func_L00_006FA680.c --diff */
#include "common.h"
#include "vu0.h"
#include "stack_args.h"

typedef struct {
    u8 pad0[0x2EF0];
    void *moby;
} Player;

/* A shot that the consoles of a game tell each other about. */
typedef struct {
    u8 pad0[4];
    u8 is_local;
    u8 f5;
    u8 is_direction;
    u8 weapon;
    u8 pad8[0xC - 8];
    s16 kind;
    s16 is_remote;
    s32 frame;
    s32 time;
    Player *shooter;
    void *shooter_moby;
    Player *target;
    void *target_unit;
    s32 target_id;
    u32 shooter_id;
    s32 id;
    s32 class_id;
    u8 pad38[0x40 - 0x38];
    vu0_q aim;
} Shot;

/* The message about a shot. The aim is two angles and a length, or a place in steps of 1/64. */
typedef struct {
    s16 aim[3];
    s32 time;
    u32 shooter_id;
    u32 target_id;
    s32 id;
    u8 kind;
    u8 weapon;
} ShotMessage;

typedef struct {
    u8 pad0[8];
    s32 connection;
    u8 padC[0x218 - 0xC];
    s32 time;
    u8 pad21C[0x258 - 0x21C];
    s32 is_offline;
    u8 pad25C[0x7F8 - 0x25C];
    u8 channel;
} NetState;

extern NetState D_001721E0;
extern struct { s32 mode; } D_0021EE54;
extern s32 D_0021DE50;
extern s32 D_0021217C[];

extern Shot *func_L00_006FA598(void);
extern Player *func_00511D30(u32);
extern void *func_L01_006B3F28(u32);
extern s32 func_0015C6F8(s32);
extern f32 func_00454208(f32, f32);
extern f32 func_004543B8(f32);
extern void func_01E9E270(s32, s32, s32, s32, s32, void *);

s32 func_L00_006FA680(u32 shooter_id, u32 target_id, s32 kind, s32 is_local, u8 weapon, s32 remote_id, s32 remote_time, const vu0_q *aim, u8 is_direction) STACK_ARGS;

/* The square root of a sum. */
static __inline__ f32 root_of(vu0_q sum) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The length of a vector, into. */
static __inline__ f32 length_into(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_mul(v, v);

    return vu0_read_x(vu0_sqrt_into(vu0_sum_xyz(squares, vu0_ones()), saved, squares));
}
static __inline__ f32 root_into(vu0_q sum, vu0_q squares) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt_into(sum, saved, squares));
}
static __inline__ f32 flat_of(vu0_q v) {
    vu0_square_self(v);
    v = vu0_sum_xy(v);
    return root_of(v);
}

/* An angle in steps of a 16-bit circle. */
static __inline__ s32 angle_steps(f32 angle) {
    return func_004543B8(angle) * 5215.18896f;
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    return root_of(vu0_dot_xyz(v, v));
}

/* An angle in steps of a 16-bit circle. */
static __inline__ void put_angle(s16 *out, f32 angle) {
    *out = (s16)(func_004543B8(angle) * 5215.18896f);
}

/* A coordinate in steps of 1/64. */
static __inline__ u16 place_steps(f32 value, u16 *steps) {
    value = value > 1024.0f ? 1024.0f : value;
    value = value < 0.0f ? 0.0f : value;
    *steps = ((u32)(s32)(value * 64.0f) << 16) >> 16;
    return *steps;
}

/* A place as three coordinates. */
static __inline__ void pack_place(s16 *out, vu0_q v) {
    u16 steps;

    out[0] = place_steps(vec_x(v), &steps);
    out[1] = place_steps(vec_y(v), &steps);
    out[2] = place_steps(vec_z(v), &steps);
}

/* Notes a shot of kind 6 or more and returns its number, or -1. A shot of this console gets a new number and is told to
 * the others; one of another console keeps the number and the time that came with it. */
s32 func_L00_006FA680(u32 shooter_id, u32 target_id, s32 kind, s32 is_local, u8 weapon, s32 remote_id, s32 remote_time, const vu0_q *aim, u8 is_direction) {
    Shot *shot;
    ShotMessage message __attribute__((aligned(16)));

    if (kind < 6 || (shot = func_L00_006FA598()) == 0) {
        return -1;
    }
    shot->kind = kind;
    shot->is_local = is_local;
    shot->weapon = weapon;
    if (aim != 0) {
        shot->aim = *aim;
        shot->is_direction = is_direction;
    } else {
        shot->aim = vu0_zero_q();
        shot->is_direction = 0;
    }
    shot->shooter_id = shooter_id;
    if (((shooter_id >> 24) & 0xF) == 0) {
        shot->shooter = func_00511D30(shooter_id);
        if (shot->shooter != 0) {
            shot->shooter_moby = shot->shooter->moby;
        } else {
            shot->shooter_moby = 0;
        }
    }
    shot->target_id = target_id;
    shot->target = 0;
    shot->target_unit = 0;
    if (D_0021EE54.mode == 1) {
        s32 type = (target_id >> 24) & 0xF;

        if (type == 0) {
            shot->target = func_00511D30(target_id);
        } else if (type == 2) {
            shot->target_unit = func_L01_006B3F28(target_id);
        }
    }
    shot->class_id = 0x106D;
    shot->f5 = 0;
    if (is_local != 0) {
        shot->is_remote = 0;
        shot->frame = (D_0021DE50 * 5 + 2) / 6;
        shot->time = D_001721E0.time;
        if (D_001721E0.is_offline == 0) {
            shot->id = func_0015C6F8(1);
            message.kind = kind;
            message.weapon = weapon;
            message.id = shot->id;
            message.shooter_id = shooter_id;
            message.target_id = target_id;
            if (shot->is_direction) {
                s16 *out = message.aim;
                vu0_q square, way;
                f32 length, flat;

                message.kind = kind | 0x80;
                square = shot->aim;
                length = length_into(square);
                way = square;
                vu0_square_self(square);
                flat = root_of(vu0_sum_xy(square));
                put_angle(out, func_00454208(flat, vec_z(way)));
                message.aim[1] = ((s32)(func_004543B8(func_00454208(vec_x(way), vec_y(way))) * 5215.18896f) << 16) >> 16;
                message.aim[2] = (s32)(length * 10922.666f);
            } else {
                pack_place(message.aim, shot->aim);
            }
            message.time = D_001721E0.time;
            if (D_001721E0.is_offline == 0) {
                func_01E9E270(D_001721E0.channel, D_001721E0.connection, -1, D_0021217C[0], sizeof(message), &message);
            }
        }
    } else {
        shot->time = remote_time;
        shot->is_remote = 1;
        shot->id = remote_id;
        shot->frame = 0;
    }
    return shot->id;
}
