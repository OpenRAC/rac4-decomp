#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Ctx {
    u8 pad0[0x10];
    s32 x10;
    s32 x14;
    u8 pad18[0x30];
    u8 *x48;
} Ctx;

extern void net_game_set_world_id(s32);
extern void net_set_game_creator(s32);

#define TAIL c->x10 = arg0; if (c->x14 == 0) { c->x14 = arg0; }
/* Reply callback for a game create request: on failure records an error code (0x35, 3 or 0x34),
   on success stores the new world id. Either way it ends the wait. */
void mp_game_create_reply(s32 arg0) {
    Ctx *c;
    u8 *p;
    s32 r;

    c = mp_session_pal;
    r = *(s32 *)((u8 *)arg0 + 0x18);
    p = c->x48;
    if (r != 0) {
        switch (r) {
        case -0x3CF:
            arg0 = 0x35;
            TAIL;
            break;
        case -0x3C7:
            arg0 = 3;
            TAIL;
            break;
        default:
            arg0 = 0x34;
            TAIL;
            break;
        }
    } else {
        net_game_set_world_id(*(s32 *)((u8 *)arg0 + 0x1C));
        net_set_game_creator(1);
    }
    p[1] = 0;
}
