/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
} VolleyMoby;

typedef struct {
    u8 pad00[0x2C];
    u16 flags;
} VolleyClass;

s32 D_L01_0022122C = 0;
extern VolleyMoby *D_L01_00247900[];
extern s32 D_00222010;
extern void *libc_memset(void *, s32, s32);
extern s32 func_00444060(vu0_q *, s32, void *, s32, f32);
extern VolleyClass *func_00476F70(VolleyMoby *);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern f32 func_00454208(f32 x, f32 y);
extern vu0_q func_004FF948(void *, f32, f32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_0042BCC0(VolleyMoby *, vu0_q, s32, f32, s32, VolleyMoby *, s32);

static __inline__ void add_step(vu0_q *v, const vu0_q *step) {
    *v = vu0_add_xyz(*v, *step);
}

static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* Fires a volley of shots from self, each at one of the nearby targets found or in a random
   direction. The more shots were counted recently, the fewer are fired. */
void func_0042BE18(VolleyMoby *self, s32 count, vu0_q base_velocity, s32 kind, s32 timer_min, s32 timer_max, s32 owner, f32 unused, f32 speed)
{
    VolleyMoby *targets[8];
    s32 found;
    s32 n;
    s32 i;
    f32 spread;
    s32 next;

    if (D_L01_0022122C >= 21) {
        count = 0;
    } else if (D_L01_0022122C >= 11) {
        if (count >= 5) {
            count = 4;
        }
    } else if (D_L01_0022122C >= 5) {
        if (count >= 6) {
            count = 5;
        }
    }
    spread = 0.14000002f;
    libc_memset(targets, 0, 32);
    found = 0;
    n = func_00444060(&self->pos, 1, self, 0, 20.0f);
    for (i = 0; i < n && found < 8; i++) {
        VolleyClass *info;
        if (D_L01_00247900[i] && (info = func_00476F70(D_L01_00247900[i])) != 0 && (info->flags & 0x38)) {
            targets[found++] = D_L01_00247900[i];
        }
    }
    next = 0;
    if (count > 0) {
        do {
            VolleyMoby *target = 0;
            vu0_q dir;

            if (next < 8) {
                target = targets[next];
            }
            next++;
            if (target == 0) {
                f32 spin = func_00472EB8(spread * 0.5f, 0.14000002f);
                dir = func_004FF948(&D_00222010, spin, func_00472F70());
            } else {
                vu0_q to = target->pos;
                vu0_q from = self->pos;
                f32 dx = vec_x(to) - vec_x(from);
                f32 dy = vec_y(to) - vec_y(from);
                dir = func_004FF948(&D_00222010, 0.14000002f, func_00454208(dx, dy));
            }
            count--;
            set_z(&dir, func_00472EB8(0.16000001f, 0.24000001f));
            add_step(&dir, &base_velocity);
            func_0042BCC0(self, dir, kind, speed, func_00472E70(timer_min, timer_max), target, owner);
        } while (count != 0);
    }
}
