/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct PathNode {
    u8 pad0[0x10];
    u8 count;
} PathNode;

typedef struct PathList {
    u8 pad0[0x48];
    PathNode *nodes[1];
} PathList;

typedef struct SquadBotVars {
    u8 pad0[0x67A];
    u8 f67A;
    u8 pad67B[0x6C0 - 0x67B];
    s32 target_object;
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
    u8 f55;
    u8 pad56[0x98 - 0x56];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    SquadBotVars *vars;
} BotMoby;

typedef struct Type2 {
    u8 pad0[0x2B0];
    s32 f2B0;
} Type2;

typedef struct Type1 {
    u8 pad0[0x2EF4];
    Type2 *f2EF4;
} Type1;

extern Type1 *current_hero;
extern vu0_q squad_bot_get_ride_position(void *arg0);
extern void squad_bot_set_stand_point(void *, vu0_q);
extern f32 moby_compute_anim_time(void *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);

/* Lift message handler: 0 records the start position, 1 moves along the path with a vertical arc, 3 sets a flag. Returns 1. */
s32 squad_bot_board_action_event(BotMoby *o, s32 msg)
{
    SquadBotVars *vars = o->vars;

    o->f48 = 0.3f;
    o->f55 |= 0x10;
    if (msg == 0) {
        o->collision = 0;
        vars->target_object = current_hero->f2EF4->f2B0;
        vars->start_position = o->position;
    } else if (msg == 1) {
        f32 t;
        f32 lift;
        vu0_q pos;
        vu0_q rise;

        squad_bot_set_stand_point(o, squad_bot_get_ride_position(o));
        t = moby_compute_anim_time(o) / (f32)o->moby_class->nodes[o->anim_sequence]->count;
        pos = vector_lerp(vars->start_position, vars->end_position, t);
        o->position = pos;
        lift = 1.0f - __builtin_fabsf(1.0f - (t + t));
        lift = lift * lift * 1.5f;
        /* qmtc2 takes a 64-bit GPR: widen the bits of lift to 64 bits. */
        __asm__("qmtc2.ni %2, %1\n\tvaddx.z %0, %0, %1x"
                : "+j"(pos), "=&j"(rise)
                : "r"((s64)*(s32 *)&lift));
        o->position = pos;
    } else if (msg == 3) {
        vars->f67A = 1;
    }
    return 1;
}
