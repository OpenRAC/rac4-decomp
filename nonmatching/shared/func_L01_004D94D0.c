/* Not matching yet: SIZE ours 452 / disc 460 (tools/try_func.py func_L01_004D94D0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x440 - 0xB0];
    union { vu0_q q; f32 f[4]; } rail;
    u8 pad450[0x4A0 - 0x450];
    void *path;
    s32 node;
    f32 part;
    u8 pad4AC[0x4C4 - 0x4AC];
    s32 way;
    u8 pad4C8[0x25CC - 0x4C8];
    s32 state;
} Hero;
typedef struct {
    u8 pad0[0x10];
    void *path;
    u8 pad14[0xC];
} Rail;
typedef struct {
    u8 pad0[0xAC];
    s32 *vars;
} Moby;

s32 D_00222248 = 0;
f32 D_0022224C = 0.0f;
extern Hero *D_003660F8[];
extern Rail *D_00222BF4;
extern void func_00495FB8(void *, vu0_q *, vu0_q *, s32 *, f32 *, s32, f32, f32, f32);

static __inline__ Rail *rail_at(Rail *rails, s32 index) {
    return rails + index;
}

static __inline__ s32 below(vu0_q a, f32 b) {
    s32 result = 1;
    if (!(vec_z(a) < b)) {
        result = 0;
    }
    return (u8)result;
}

static __inline__ s32 lower(f32 a, f32 b) {
    s32 result = 1;
    if (!(a < b)) {
        result = 0;
    }
    return (u8)result;
}

/* Keeps every player who hangs on one of the object's rails at its height, in one of four ways. */
void func_L01_004D94D0(Moby *moby, s32 index) {
    Rail *rail = rail_at(D_00222BF4, moby->vars[index]);
    Hero *hero;
    s32 i;

    for (i = 0; hero = D_003660F8[i], i < 10; i++) {
        if (hero && (hero->state == 0x27 || hero->state == 0x2A) && hero->path == rail->path) {
            vu0_q before = hero->rail.q;

            func_00495FB8(hero->path, &hero->pos, &hero->rail.q, &hero->node, &hero->part, hero->way, 999.0f, 2.0f, 2.5f);
            if (D_00222248 == 1) {
                if (below(before, hero->rail.f[2])) {
                    hero->pos = vu0_add_z(hero->pos, vu0_float_x(hero->rail.f[2] - vec_z(before) + D_0022224C));
                }
            }
            if (D_00222248 == 2) {
                hero->pos = vu0_set_z(hero->pos, vu0_float_x(hero->rail.f[2] + D_0022224C));
            }
            if (D_00222248 == 3) {
                hero->pos = hero->rail.q;
                hero->pos = vu0_add_z(hero->pos, vu0_load_x(D_0022224C));
            }
            if (D_00222248 == 4) {
                hero->pos = vu0_set_xy(hero->pos, hero->rail.q);
            }
        }
    }
}
