/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

static __inline__ void set_x_at(vu0_q *v, f32 x) { *v = vu0_set_x(*v, vu0_float_x(x)); }
static __inline__ void set_y_at(vu0_q *v, f32 y) { *v = vu0_set_y(*v, vu0_float_x(y)); }
static __inline__ void set_z_at(vu0_q *v, f32 z) { *v = vu0_set_z(*v, vu0_float_x(z)); }

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xB8 - 0x20];
    s32 fB8;
} Moby_42F520;

extern void func_004EA1C8(vu0_q *, vu0_q *, s32);
extern f32 func_00472630(f32, f32);
extern Moby_42F520 *func_00430FF8(vu0_q *, vu0_q *, s32, s32, s32);

/* Spawns a particle just ahead of the moby along its direction with a random spread, and hands it
   the moby's value. spread is read before it is set, as on the disc. */
void func_0042F520(Moby_42F520 *moby) {
    vu0_q point;
    vu0_q spread;
    Moby_42F520 *particle;

    func_004EA1C8(&moby->pos, &point, 0);
    point = vu0_scale_lit(point, 0.75f);
    point = vu0_add_xyz(point, moby->pos);
    set_x_at(&spread, func_00472630(0.02f, 0.1f));
    set_y_at(&spread, func_00472630(0.02f, 0.1f));
    set_z_at(&spread, func_00472630(0.02f, 0.1f));
    particle = func_00430FF8(&point, &spread, 0, 0, 0);
    if (particle != 0) {
        particle->fB8 = moby->fB8;
    }
}
