/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct PathNode {
    u8 pad0[0x10];
    u8 count;
} PathNode;

typedef struct PathList {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x34];
    PathNode *nodes[1];
} PathList;

typedef struct Target {
    u8 pad0[0x10];
    vu0_q position;
} Target;

typedef struct SquadBotVars {
    u8 pad0[0x6C0];
    Target *target_object;
    u8 pad6C4[0x6F0 - 0x6C4];
    vu0_q end_position;
    vu0_q start_position;
} SquadBotVars;

typedef struct BotMoby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x24 - 0x20];
    PathList *moby_class;
    u8 pad28[0x48 - 0x28];
    f32 f48;
    u8 pad4C[0x54 - 0x4C];
    u8 anim_sequence;
    u8 pad55[0x98 - 0x55];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    SquadBotVars *vars;
} BotMoby;

extern vu0_q squad_bot_find_dismount_spot(void *arg0);
extern void squad_bot_set_stand_point(void *, vu0_q);
extern f32 moby_compute_anim_time(void *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void moby_stop_action(void *object, s32 mode, s32 temporary);

/* Lift message handler: 0 moves to just above the target, 1 moves along the path with a vertical arc,
 * 4 clears the target. Returns 1. */
s32 squad_bot_disembark_action_event(BotMoby *o, s32 msg)
{
    SquadBotVars *vars = o->vars;
    vu0_q up;
    vu0_q pos;
    vu0_q cur;

    o->f48 = 0.3f;
    if (msg == 0) {
        pos = vars->target_object->position;
        up = vu0_scalar(0x3F800000);
        cur = vu0_add_z(vu0_copy(pos), up);
        o->position = cur;
        vars->start_position = cur;
        squad_bot_set_stand_point(o, squad_bot_find_dismount_spot(o));
    } else if (msg == 1) {
        f32 t;
        f32 lift;
        vu0_q delta;

        t = moby_compute_anim_time(o) / (f32)o->moby_class->nodes[o->anim_sequence]->count;
        pos = vector_lerp(vars->start_position, vars->end_position, t);
        lift = 1.0f - fabs_asm(1.0f - (t + t));
        lift *= lift;
        up = vu0_scalar(*(s32 *)&lift);
        cur = o->position;
        pos = vu0_add_z(pos, up);
        delta = vu0_sub_xyz(pos, cur);
        o->position = vu0_add_xyz(cur, delta);
        if (0.9f < t) {
            o->collision = o->moby_class->collision;
            moby_stop_action(o, 0x11, 0);
        }
    } else if (msg == 4) {
        vars->target_object = 0;
    }
    return 1;
}
