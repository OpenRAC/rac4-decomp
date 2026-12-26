/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

extern s32 moby_get_bangle_points(u8 *, void *, void *, s32);
extern void moby_part_bounding_sphere(u8 *, s32, void *);
extern vu0_q moby_inverse_rotate_vector(u8 *, vu0_q, s32);

/* Sets up a debris moby's variables: velocity, spin, gravity, lifetime, bounce sound, mode and pivot. */
void debris_moby_init_vars(u8 *moby, s32 mode, s32 index, vu0_q *velocity, vu0_q *spin, s32 sound, s32 life, s32 extra, f32 gravity) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    vu0_q center;
    vu0_q v;
    vu0_q off;
    gravity *= 0.00040000002f;
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) |= 0x100;
    *(vu0_q *)pvars = *velocity;
    *(vu0_q *)(pvars + 0x10) = *spin;
    *(f32 *)(pvars + 0x38) = 0.45f;
    *(f32 *)(pvars + 0x3C) = 0.040000003f;
    *(f32 *)(pvars + 0x40) = 0.5f;
    *(f32 *)(pvars + 0x44) = 0.015707964f;
    *(f32 *)(pvars + 0x48) = gravity;
    *(f32 *)(pvars + 0x4C) = 0.0025132743f;
    *(s16 *)(pvars + 0x34) = life;
    pvars[0x5E] = sound;
    *(s32 *)(pvars + 0x60) = extra;
    pvars[0x5D] = mode;
    pvars[0x58] = 0;
    pvars[0x5C] = 0;
    *(s32 *)(pvars + 0x30) = 0;
    switch (mode) {
    case 0:
        *(vu0_q *)(pvars + 0x20) = vu0_scale_xyz(*(vu0_q *)moby, vu0_const_x(0x3A800000));
        {
            f32 w = *(f32 *)(moby + 0xC) * 0.0009765625f;
            *(vu0_q *)(pvars + 0x20) = vu0_set_w(*(vu0_q *)(pvars + 0x20), vu0_upper((u64)*(u32 *)&w << 32));
        }
        off = *(vu0_q *)(moby + 0x10);
        v = *(vu0_q *)(pvars + 0x20);
        v = vu0_sub_xyz(v, off);
        *(vu0_q *)(pvars + 0x20) = v;
        *(vu0_q *)(pvars + 0x20) = moby_inverse_rotate_vector(moby, v, 0);
        break;
    case 2:
        *(s16 *)(pvars + 0x36) = index;
        *(u16 *)(moby + 0x74) = (1 << index) | 0x8000;
        pvars[0x58] = moby_get_bangle_points(moby, pvars + 0x20, *(void **)(pvars + 0x30), index);
        off = *(vu0_q *)(moby + 0x10);
        v = *(vu0_q *)(pvars + 0x20);
        v = vu0_sub_xyz(v, off);
        *(vu0_q *)(pvars + 0x20) = v;
        *(vu0_q *)(pvars + 0x20) = moby_inverse_rotate_vector(moby, v, 0);
        break;
    case 3:
        *(vu0_q *)(pvars + 0x20) = vu0_scale_xyz(*(vu0_q *)moby, vu0_const_x(0x3A800000));
        {
            f32 w = *(f32 *)(moby + 0xC) * 0.0009765625f;
            *(vu0_q *)(pvars + 0x20) = vu0_set_w(*(vu0_q *)(pvars + 0x20), vu0_upper((u64)*(u32 *)&w << 32));
        }
        off = *(vu0_q *)(moby + 0x10);
        v = *(vu0_q *)(pvars + 0x20);
        v = vu0_sub_xyz(v, off);
        *(vu0_q *)(pvars + 0x20) = v;
        *(vu0_q *)(pvars + 0x20) = moby_inverse_rotate_vector(moby, v, 0);
        break;
    case 1:
        *(s16 *)(pvars + 0x36) = index;
        *(u16 *)(moby + 0x74) = (1 << index) | 0x8000;
        moby_part_bounding_sphere(moby, index, &center);
        off = *(vu0_q *)(moby + 0x10);
        v = center;
        v = vu0_sub_xyz(v, off);
        *(vu0_q *)(pvars + 0x20) = v;
        *(vu0_q *)(pvars + 0x20) = moby_inverse_rotate_vector(moby, v, 0);
        break;
    }
}
