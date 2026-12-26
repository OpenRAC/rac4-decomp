/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x70];
    s32 lastTime;
    u8 pad74[0x10];
    s32 f84;
    u8 pad88[0xE];
    s16 f96;
    Moby *target;
    s16 f9C;
    s16 f9E;
} ShotNetVars;

typedef struct {
    Moby *held;
    u8 pad4[0x24];
    s32 reached;
} CarryVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31[0x36];
    u8 f67;
    u8 pad68[0x44];
    void *vars;
    u8 padB0[0xC];
    s16 oClass;
};

typedef struct Handle Handle;
typedef struct {
    u8 pad0[0x10];
    Moby *(*moby)(Handle *);
} HandleVtable;

struct Handle {
    u8 pad0[0x14];
    HandleVtable *vtable;
};

typedef struct {
    u8 pad0[0x22F0];
    Moby *vehicle;
    u8 pad22F4[0x20];
    s32 mode;
} Player;

typedef struct {
    u8 pad0[8];
    s32 time;
    s32 kind;
    s32 sender;
    u32 id;
} Event;

extern Player *hero_by_player[];
extern Moby *mine_find_by_id(u32, u32);
extern Handle *guber_find_by_id(s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q from, vu0_q to)
{
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(vu0_sub_xyz(to, from)), vu0_ones()), saved));
}

/* Applies a network event to the moby it names, or to the carrier of a player. */
void shot_apply_net_event(Event *event)
{
    u32 player = event->id >> 16;
    u32 index = event->id & 0xFFFF;
    Moby *moby;
    ShotNetVars *vars;
    Moby *target;
    Handle *handle;
    Player *hero;
    Moby *carrier;

    if (event->kind & 0x40) {
        if (player < 10) {
            hero = hero_by_player[player];
            if (hero != 0) {
                carrier = 0;
                if (hero->mode == 2) {
                    carrier = hero->vehicle;
                }
                if (carrier != 0 && carrier->oClass == 0x2094) {
                    CarryVars *carry = carrier->vars;

                    moby = carry->held;
                    if (moby != 0) {
                        carry->reached = 1;
                    }
                }
            }
        }
        return;
    }
    moby = mine_find_by_id(player, index);
    if (moby == 0) {
        return;
    }
    vars = moby->vars;
    switch (event->kind) {
    case 0x10:
        moby->f67 = 1;
        moby->f30 = 0xFF;
        break;
    case 0x20:
        if (vars->lastTime != 0 && vars->lastTime < event->time) {
            return;
        }
        vars->lastTime = event->time;
        handle = guber_find_by_id(event->sender);
        if (handle == 0) {
            return;
        }
        target = handle->vtable->moby(handle);
        if (target == 0) {
            return;
        }
        if (target->state == 0xFE) {
            return;
        }
        if (target->state == 0xFD) {
            return;
        }
        if (20.0f < distance(target->pos, moby->pos)) {
            return;
        }
        if (moby->state & 0x10) {
            vars->target = target;
            vars->f9C = 0x1F4;
        } else {
            moby->state |= 0x10;
            sound_play_moby_pal(0, 0, moby);
            vars->f84 = 0;
            vars->target = target;
            vars->f9C = 0x1F4;
            vars->f96 = 1;
            vars->f9E = 6;
        }
        break;
    }
}
