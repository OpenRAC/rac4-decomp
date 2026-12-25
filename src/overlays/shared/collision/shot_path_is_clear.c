/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct { vu0_q v; } Q;

typedef struct {
    u8 pad0[0xC];
    f32 fC;
    vu0_q pos;
    u8 f20;
} Moby;

typedef struct {
    u8 pad0[0x78];
    f32 f78;
    u8 pad7C[0xA4];
    vu0_q f120;
} Info;

extern Moby *D_00247BC0[];
extern s32 D_0021E894;
extern s32 func_0047BC10(Moby *m);
extern Info *func_004765F0(Moby *m);
extern s32 moving_point_misses_sphere(vu0_q a, vu0_q b, vu0_q c, vu0_q d, f32 e, f32 f, f32 g);

#define ALIVE(o) ((o) != 0 && (o)->f20 != 0xFE && (o)->f20 != 0xFD)

/* Returns 0 if a shot along the path would hit a living moby that shares a kind bit with self, 1
   if the path is clear; the radius is 0.3 when b is out of range. */
s32 shot_path_is_clear(Moby *self, vu0_q to, f32 speed, f32 radius) {
    s32 i;
    Q q;

    q = *(Q *)&self->pos;
    *(vu0_q *)&q = vu0_add_z(*(vu0_q *)&q, vu0_float_x(self->fC * 0.0009765625f));
    if (radius < 0.0f || radius > 5.0f) {
        radius = 0.3f;
    }
    for (i = 0; i < D_0021E894; i++) {
        Moby *m = D_00247BC0[i];
        if (m != 0 && m != self && ALIVE(m)) {
            if (func_0047BC10(m) & func_0047BC10(self)) {
                f32 r = m->fC * 0.0009765625f;
                vu0_q extra = 0;
                Info *info = func_004765F0(m);
                if (info != 0) {
                    extra = info->f120;
                    r = info->f78;
                }
                if ((moving_point_misses_sphere(*(vu0_q *)&q, to, vu0_add_z(m->pos, vu0_float_x(r)), extra, radius, speed, r) ^ 1) & 0xFF) {
                    return 0;
                }
            }
        }
    }
    return 1;
}
