/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern f32 collision_sweep_sphere(vu0_q, vu0_q, s32, s32, f32);
extern void walker_raise_body(f32, u8 *, u8 *);
extern vu0_q coll_normal;

/* Joins two halves into one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* When the vehicle is not in state 3 to 5, probes the ground 1.5 units below a point ahead and
   raises the walker body by how close the hit is, if the surface is flat enough. */
void walker_step_up_ahead(u8 *moby, u8 *vars) {
    s32 vehicle_state = (*(u8 **)(moby + 0xB8))[0x20];
    vu0_q pos;
    f32 hit_fraction;

    if (vehicle_state < 6) {
        if (vehicle_state >= 3) {
            return;
        }
    }
    {
        pos = vu0_add_xyz(*(vu0_q *)(moby + 0x10), vu0_scale_xyz(*(vu0_q *)(moby + 0xE0), vu0_const_x(0x3F59999A)));
        hit_fraction = collision_sweep_sphere(pos, vu0_sub_xyz(pos, join(vu0_xy_const(0, 0), vu0_z_const(0x3E800000))), 6, 0, 1.5f);
        if (hit_fraction < 1.0f) {
            vu0_normalize(&coll_normal);
            if (vu0_lane_z(coll_normal) > 0.6f) {
                walker_raise_body((1.0f - hit_fraction) * 0.25f, moby, vars);
            }
        }
    }
}
