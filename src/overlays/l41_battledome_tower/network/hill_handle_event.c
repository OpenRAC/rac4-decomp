/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    u32 flags;
    s32 time;
    s32 sender_id;
} HillMessage;

typedef struct {
    vu0_q rows[3];
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    s32 f0;
    s32 move_time;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x24 - 0x14];
    f32 size_x;
    f32 f28;
    u8 pad2C[2];
    u8 is_round;
    u8 pad2F;
    s32 cuboid_index;
    s32 used_cuboid_mask;
} HillArea;

typedef struct {
    u8 pad0[0x50];
    HillArea area;
} HillVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    HillVars *vars;
} Moby;

typedef struct {
    u8 f;
} Flag;

extern s32 *local_net_id_pointer;
extern Cuboid *level_cuboids;
extern void guber_event_read(void *, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void hill_hold_timer_start(s32, s32);
extern void hill_add_held_time(s32, s32);

static __inline__ s32 is_own(HillMessage *message) {
    Flag own;

    own.f = 0;
    if (message) {
        own.f = message->sender_id == *local_net_id_pointer;
    }
    return own.f;
}

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_square(v);

    return vu0_sqrt_into(vu0_sum_xyz(squares, vu0_ones()), saved, squares);
}

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ void change_state(Moby *o, s32 state) {
    if (o->state != state) {
        moby_set_state(o, state, -1);
    }
}

/* Follows another player's message about the object: which cuboid it stands on, its state, and two times. */
void hill_handle_event(Moby *moby, HillMessage *message) {
    HillVars *vars = moby->vars;
    HillArea *area = &vars->area;

    if (is_own(message)) {
        return;
    }
    switch (message->flags & 0xF) {
    case 0: {
        Cuboid *box;

        guber_event_read(message, &vars->area.cuboid_index, 4);
        guber_event_read(message, &vars->area.used_cuboid_mask, 4);
        box = &level_cuboids[vars->area.cuboid_index];
        moby->position = *(vu0_q *)&box->f30;
        if (box->f3C == 1.0f) {
            vars->area.is_round = 1;
        } else {
            vars->area.is_round = 0;
        }
        vu0_store_x(&vars->area.size_x, length(box->rows[1]));
        vu0_store_x(&vars->area.f28,
                    length(vu0_turn(join(vu0_xy_const(0x3F800000, 0x3F800000), vu0_z_const(0x3F800000)), box->rows)));
        area->move_time = message->time;
        change_state(moby, 2);
        break;
    }
    case 1:
        change_state(moby, 3);
        break;
    case 2: {
        s32 player;
        s32 time;

        guber_event_read(message, &player, 4);
        guber_event_read(message, &time, 4);
        hill_hold_timer_start(player, time);
        break;
    }
    case 3: {
        s32 player;
        s32 time;

        guber_event_read(message, &player, 4);
        guber_event_read(message, &time, 4);
        hill_add_held_time(player, time);
        break;
    }
    }
}
