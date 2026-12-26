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
    Moby *moby;
    u8 padF4[0x6C];
} CameraSeat;

typedef struct {
    u8 pad0[0x70];
    u8 f70[0x20];
    vu0_q side;
    vu0_q front;
    vu0_q fB0;
    vu0_q orbit_angles;
    vu0_q fD0;
} CameraOrbitBlend;

typedef struct {
    u8 pad0[0x150];
    CameraSeat seat;
    CameraOrbitBlend view;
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
void camera_blend_compute_orbit_angles(s32 index) {
    Player *player = &cameras[index];
    CameraSeat *seat = &player->seat;
    CameraOrbitBlend *view = &player->view;
    Vector side, up, front;

    side.q = unit_of(seat->moby->axes[0]);
    up.q = unit_of(seat->moby->axes[1]);
    front.q = unit_of(seat->moby->axes[2]);
    copy(&view->side, &side.q);
    copy(&view->front, &front.q);
    camera_get_orbit_angles(view->f70, &view->orbit_angles, seat->f40, &side.q, &up.q, &front.q);
    view->fB0 = view->fD0;
}
