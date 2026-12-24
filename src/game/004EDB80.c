/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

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

extern Camera D_00229BC0;
extern void func_004700B0(Moby *, s32, s32, s32);
extern void func_004706F0(Moby *);

static __inline__ void face(vu0_q *basis, const vu0_q *view) {
    vu0_q back = vu0_const_x(0xBF800000);

    basis[0] = vu0_scale_xyz(view[1], back);
    basis[1] = vu0_scale_xyz(view[0], back);
    basis[2] = view[2];
}

/* Holds an object just in front of the camera, turned to face it and fully opaque. */
void func_004EDB80(Moby *moby) {
    if (moby != NULL && moby->f20 != 0xFE && moby->f20 != 0xFD) {
        const vu0_q *view = D_00229BC0.f20;

        moby->f10 = vu0_sub_xyz(vu0_add_xyz(D_00229BC0.f0, vu0_scale_xyz(view[0], vu0_const_x(0x40400000))),
                                vu0_scale_xyz(view[0], vu0_const_x(0x4029999A)));
        face(moby->fC0, view);
        moby->f23 = 0xFF;
        func_004700B0(moby, 0xFF, 0xFF, 0xFF);
        func_004706F0(moby);
    }
}
