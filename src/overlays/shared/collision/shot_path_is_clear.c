/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct { vu0_q v; } QuadVector;

typedef struct {
    u8 pad0[0xC];
    f32 bounding_radius;
    vu0_q pos;
    u8 state;
} Moby;

typedef struct {
    u8 pad0[0x78];
    f32 hit_radius;
    u8 pad7C[0xA4];
    vu0_q velocity;
} Info;

extern Moby *D_00247BC0[];
extern s32 target_moby_count;
extern s32 moby_get_target_flags(Moby *m);
extern Info *moby_get_motion_vars(Moby *m);
extern s32 moving_point_misses_sphere(vu0_q a, vu0_q b, vu0_q c, vu0_q d, f32 e, f32 f, f32 g);

#define ALIVE(o) ((o) != 0 && (o)->state != 0xFE && (o)->state != 0xFD)

/* Returns 0 if a shot along the path would hit a living moby that shares a kind bit with self, 1
   if the path is clear; the radius is 0.3 when b is out of range. */
s32 shot_path_is_clear(Moby *self, vu0_q to, f32 speed, f32 radius) {
    s32 i;
    QuadVector q;

    q = *(QuadVector *)&self->pos;
    *(vu0_q *)&q = vu0_add_z(*(vu0_q *)&q, vu0_float_x(self->bounding_radius * 0.0009765625f));
    if (radius < 0.0f || radius > 5.0f) {
        radius = 0.3f;
    }
    for (i = 0; i < target_moby_count; i++) {
        Moby *m = D_00247BC0[i];
        if (m != 0 && m != self && ALIVE(m)) {
            if (moby_get_target_flags(m) & moby_get_target_flags(self)) {
                f32 r = m->bounding_radius * 0.0009765625f;
                vu0_q extra = 0;
                Info *info = moby_get_motion_vars(m);
                if (info != 0) {
                    extra = info->velocity;
                    r = info->hit_radius;
                }
                if ((moving_point_misses_sphere(*(vu0_q *)&q, to, vu0_add_z(m->pos, vu0_float_x(r)), extra, radius, speed, r) ^ 1) & 0xFF) {
                    return 0;
                }
            }
        }
    }
    return 1;
}
