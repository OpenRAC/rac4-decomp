#include "common.h"
#include "vu0.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_send_app(u8, void *, s32, s32, s32, s32);
extern u8 online_session_state[];
extern s32 D_00212134[];

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 fC;
    u8 player_and_kind;
    u8 flags;
    u8 fF;
} HeroPointMessage;

/* Builds a 16-byte message from a point, the player index and two state bytes, with flags for
   the other arguments, and sends it to the other consoles unless the network state at +0x258 is
   set. */
void hero_net_send_point_message(u8 *hero, vu0_q *point, s32 arg2, s8 arg3, s32 arg4) {
    HeroPointMessage msg;
    u8 *p;
    vu0_q position;

    msg.player_and_kind = hero[0x2F10];
    msg.fC = hero[0x31CD];
    msg.flags = hero[0x31CE];
    if (arg2 != 0) {
        msg.flags |= 0x40;
    }
    if (arg4 != 0) {
        msg.flags |= 0x20;
    }
    msg.player_and_kind |= (arg3 + 1) << 4;
    p = online_session_state;
    position = *point;
    msg.x = vec_x(position);
    msg.y = vec_y(position);
    msg.z = vec_z(position);
    if (*(s32 *)(p + 0x258) == 0) {
        dme_send_app(p[0x7F8], *(void **)(p + 8), -1, D_00212134[0], 0x10, (s32)&msg);
    }
}
