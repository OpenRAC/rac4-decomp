#include "common.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x28B];
    u8 x28B;
    u8 pad28C[0x5F0 - 0x28C];
    s32 x5F0;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *pvars;
} Moby;

typedef struct {
    u32 x0;
} Info;

extern void *shot_spawn(f32, u128 *, u128 *, Moby *, s32, Info *, s32, u32, f32);
extern void shot_set_kind(u8 *, s32);
extern void shot_set_life(void *, s16);
extern void flash_spawn(s32, u128, u128 *, s32, u32, u32, f32, f32, f32);

/* Spawns an effect from a to b on moby m, then a second effect at a. */
void turret_fire_shot_at(Moby *m, u128 a, u128 b)
{
    Vars *v = m->pvars;
    Info c;
    void *r;

    c.x0 = 0x80000000;
    r = shot_spawn(10.0f, &a, &b, m, 1, &c, -1, 0xFFFFFFFF, (f32)v->x28B);
    if (r != 0) {
        shot_set_kind(r, 4);
        shot_set_life(r, 0x19);
        flash_spawn(v->x5F0, a, 0, -1, 0x84204080, 0x84204080, 0.5f, 1.0f, 1.25f);
    }
}
