/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct { f32 f0; } S4;
extern S4 seconds_per_frame;
extern vu0_q func_00477C98(f32, f32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void func_00492D80(vu0_q *, vu0_q *, s32, s32);
extern s32 rand_below(s32);
typedef struct {
    char pad0[0xA0];
    vu0_q position;
    char padB0[0x150 - 0xB0];
    vu0_q velocity;
    char pad160[0x2E0 - 0x160];
    f32 f2E0;
    char pad2E4[0x1E46 - 0x2E4];
    s16 f1E46;
    char pad1E48[0x25C4 - 0x1E48];
    f32 f25C4;
    char pad25C8[0x2E14 - 0x25C8];
    f32 f2E14;
} Type1;
static __inline__ void add3(vu0_q *o, vu0_q a, vu0_q b) { *o = vu0_add_xyz(a, b); }
static __inline__ void pack4(vu0_q *o, f32 x, f32 y, f32 z) { *o = vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z)); }
static __inline__ f32 rate_rand(f32 lo, f32 hi, Type1 *p) { return rand_range(seconds_per_frame.f0 * lo * p->f25C4, seconds_per_frame.f0 * hi * p->f25C4); }
/* Once a counter passes limit, emits a gray particle above the hero and restarts the counter at
   a random value below base. */
void func_00513D98(Type1 *hero, s32 base, s32 limit)
{
    s32 vf15;
    if (++hero->f1E46 > limit) {
        vu0_q pos;
        vu0_q vel;
        f32 dir[2];
        f32 angle;
        f32 speed;
        f32 vx;
        f32 vy;
        f32 vz;
        {
            vu0_q r = func_00477C98(-0.15f, 0.15f);
            f32 z = hero->f2E0 + 0.1f;
            add3(&pos, vu0_add_xyz(hero->position, r), vu0_scale_xyz(hero->velocity, vu0_const_x(0x41000000)));
            pos = vu0_set_z(pos, vu0_float_x(z));
        }
        angle = rand_angle();
        speed = rate_rand(0.0f, 3.0f, hero);
        vu0_sin_cos(angle, dir, vf15);
        vx = dir[1] * speed + vec_x(hero->velocity) * 0.75f;
        vy = dir[0] * speed + vec_y(hero->velocity) * 0.75f;
        vz = rate_rand(3.0f, 6.5f, hero);
        pack4(&vel, vx, vy, vz);
        {
            s32 time = rand_int(0x5A, 0x78);
            if (hero->f2E14 < 0.25f)
                func_00492D80(&pos, &vel, 3, time);
            else
                func_00492D80(&pos, &vel, 1, time);
        }
        hero->f1E46 = rand_below(base);
    }
}
