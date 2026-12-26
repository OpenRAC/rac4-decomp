#include "common.h"
#include "vu0.h"
#include "pal/profile_001721E0.h"
#include "names/pal/game.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0xA99];
    u8 fA99;
    u8 padA9A[2];
    u8 fA9C;
} EntityState;

typedef struct {
    u8 pad0[0x2F10];
    u8 player_index;
    u8 pad2F11[0x17];
    EntityState *f2F28;
} Hero;

typedef struct {
    f32 pos[3];
    u8 fC, player_index, fE;
} HeroPositionEvent;

extern s32 D_002121B4[];
extern s32 dme_send_app(u8, void *, s32, s32, s32, s32);

/* Pack a position and three entity bytes for the network event. */
void hero_send_position_event(Hero *arg0, const vu0_q *position, s32 arg2)
{
    HeroPositionEvent event;
    EntityState *state = arg0->f2F28;
    vu0_q pos;
    u8 *profile;

    event.player_index = arg0->player_index;
    event.fC = state->fA9C;
    event.fE = state->fA99;
    if (arg2)
        event.fE |= 0x40;

    profile = (u8 *)&online_session_state_pal;
    pos = *position;
    event.pos[0] = vec_x(pos);
    event.pos[1] = vec_y(pos);
    event.pos[2] = vec_z(pos);

    if (*(s32 *)(profile + 0x258) == 0)
        dme_send_app(profile[0x7F8], *(void **)(profile + 8),
                      -1, D_002121B4[0], 16, (s32)&event);
}
