/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0xC0];
    vu0_q axes[3];
} Moby;

typedef struct {
    u8 pad0[0x40];
    u8 f40[0xB0];
    Moby *fF0;
    u8 padF4[0x6C];
} Seat;

typedef struct {
    u8 pad0[0x70];
    u8 f70[0x20];
    vu0_q f90;
    vu0_q fA0;
    vu0_q fB0;
    vu0_q fC0;
    vu0_q fD0;
} View;

typedef struct {
    u8 pad0[0x150];
    Seat seat;
    View view;
    u8 pad390[0xE0];
} Player;

typedef struct {
    vu0_q q;
} Vector;

extern Player cameras[];
extern void camera_get_orbit_angles(void *, vu0_q *, void *, vu0_q *, vu0_q *, vu0_q *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ void copy(vu0_q *dst, const vu0_q *src) {
    *dst = *src;
}
/* Works out a player's view from the three axes of the object it sits in, each scaled to length 1. */
void func_0043B4B8(s32 index) {
    Player *player = &cameras[index];
    Seat *seat = &player->seat;
    View *view = &player->view;
    Vector side, up, front;

    side.q = unit_of(seat->fF0->axes[0]);
    up.q = unit_of(seat->fF0->axes[1]);
    front.q = unit_of(seat->fF0->axes[2]);
    copy(&view->f90, &side.q);
    copy(&view->fA0, &front.q);
    camera_get_orbit_angles(view->f70, &view->fC0, seat->f40, &side.q, &up.q, &front.q);
    view->fB0 = view->fD0;
}
