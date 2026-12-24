/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct Info {
    u8 pad0[0x24];
    f32 f24;
} Info;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    Info *f24;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x70 - 0x36];
    f32 f70;
    u8 pad74[0xAC - 0x74];
    s32 *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
    u8 padF0[8];
    f32 fF8;
    u8 padFC[4];
} Moby;

extern Moby *D_00222914;
extern void func_00473A88(Moby *, u8, s32);
extern f32 func_00453B10(f32, f32);
extern void func_004FE1F0(vu0_q *, f32);


/* Keeps the object 17 below the one its data names and turns both with the height it was off by. */
void func_L13_004DD8C8(Moby *m) {
    if (m->fAC != 0) {
        Moby *o = &D_00222914[*m->fAC];
        if (o != 0) {
            if (m->f20 == 0) {
                m->f10 = vu0_set_z(m->f10, vu0_float_x(vu0_lane_z(o->f10) - 17.0f));
                m->f34 |= 0x100;
                func_00473A88(m, 1, -1);
            } else {
                f32 d = vec_z(m->f10) - vu0_lane_z(o->f10) + 17.0f;
                if (d > 0.01f || d < 0.01f) {
                    m->f10 = vu0_set_z(m->f10, vu0_float_x(vu0_lane_z(o->f10) - 17.0f));
                    o->fF8 = m->fF8 = func_00453B10(m->fF8, d * 16.580627f);
                }
            }
            m->f70 = m->f24->f24 * 4.9f;
            func_004FE1F0(m->fC0, m->fF8);
            m->fC0[2] = vu0_scale_xyz(m->fC0[2], vu0_const_x(0x3F28C043));
        }
    }
}
