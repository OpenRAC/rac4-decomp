#include "common.h"
#include "vu0.h"
#include "names/net.h"
#include "names/resident_data.h"


typedef struct {
    u8 pad0[0xA99];
    u8 fA99;
    u8 padA9A[2];
    u8 fA9C;
} EntityState;

typedef struct {
    u8 pad0[0x2F10];
    u8 f2F10;
    u8 pad2F11[0x17];
    EntityState *f2F28;
} Entity;

typedef struct {
    f32 pos[3];
    u8 fC, fD, fE;
} PositionEvent;

extern s32 D_00212134[];
extern u8 online_session_state[];
extern s32 dme_send_app(u8, void *, s32, s32, s32, s32);

/* Pack a position and three entity bytes for the network event. */
void func_005198B8(Entity *arg0, const vu0_q *position, s32 arg2)
{
    PositionEvent event;
    EntityState *state = arg0->f2F28;
    vu0_q pos;
    u8 *profile;

    event.fD = arg0->f2F10;
    event.fC = state->fA9C;
    event.fE = state->fA99;
    if (arg2)
        event.fE |= 0x40;

    profile = (u8 *)&online_session_state;
    pos = *position;
    event.pos[0] = vec_x(pos);
    event.pos[1] = vec_y(pos);
    event.pos[2] = vec_z(pos);

    if (*(s32 *)(profile + 0x258) == 0)
        dme_send_app(profile[0x7F8], *(void **)(profile + 8),
                      -1, D_00212134[0], 16, (s32)&event);
}
