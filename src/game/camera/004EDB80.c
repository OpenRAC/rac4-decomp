/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20[3];
} Camera;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[2];
    u8 f23;
    u8 pad24[0x9C];
    vu0_q fC0[3];
} Moby;

extern Camera camera_position;
extern void func_004700B0(Moby *, s32, s32, s32);
extern void moby_update_bounds(Moby *);

static __inline__ void face(vu0_q *basis, const vu0_q *view) {
    vu0_q back = vu0_const_x(0xBF800000);

    basis[0] = vu0_scale_xyz(view[1], back);
    basis[1] = vu0_scale_xyz(view[0], back);
    basis[2] = view[2];
}

/* Holds an object just in front of the camera, turned to face it and fully opaque. */
void func_004EDB80(Moby *moby) {
    if (moby != NULL && moby->f20 != 0xFE && moby->f20 != 0xFD) {
        const vu0_q *view = camera_position.f20;

        moby->f10 = vu0_sub_xyz(vu0_add_xyz(camera_position.f0, vu0_scale_xyz(view[0], vu0_const_x(0x40400000))),
                                vu0_scale_xyz(view[0], vu0_const_x(0x4029999A)));
        face(moby->fC0, view);
        moby->f23 = 0xFF;
        func_004700B0(moby, 0xFF, 0xFF, 0xFF);
        moby_update_bounds(moby);
    }
}
