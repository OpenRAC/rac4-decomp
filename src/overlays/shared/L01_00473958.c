/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x30 - 0x20];
    u8 update_dist;
    u8 pad31;
    s16 draw_dist;
    u16 flags;
    u8 pad36[0x67 - 0x36];
    s8 kind;
    u8 pad68[0x6E - 0x68];
    s16 sound;
    u8 pad70[0xB8 - 0x70];
    void *owner;
    u8 padBC[0xC0 - 0xBC];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern Moby *func_0046B930(s32, s32);
extern f32 func_00472690(void);
extern void func_L01_00473B28(Moby *, f32, f32);
extern void func_004706F0(Moby *);
extern void func_00473A88(Moby *, s32, s32);

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* Spawns an object at a point, turned at random about the vertical, flat until it grows. */
Moby *func_L01_00473958(void *owner, vu0_q position) {
    Moby *moby = func_0046B930(0x2609, 1);

    if (moby != 0) {
        moby->owner = owner;
        moby->position = position;
        moby->angle[2] = func_00472690();
        euler_basis(moby, moby->angle);
        func_L01_00473B28(moby, 4.0f, 0.0f);
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x40;
        moby->flags |= 0x100;
        func_004706F0(moby);
        func_00473A88(moby, 0, -1);
    }
    return moby;
}
