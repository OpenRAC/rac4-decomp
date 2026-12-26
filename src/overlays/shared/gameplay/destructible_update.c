/* cflags: -O2 -G8 -mno-split-addresses */
#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x50];
    f32 health;
    u8 pad54[0xF0 - 0x54];
    u8 fF0;
} DestructiblePvars;

typedef struct {
    u8 pad0[0x10];
    u128 position;
    u8 pad20[0x50];
    f32 f70;
    u8 pad74[0xAC - 0x74];
    DestructiblePvars *pvars;
} Moby;

extern u128 zero_vector;

void func_0057CA68(Moby *);
void func_00556728(Moby *, s32 *, s32 *);
s32 func_003CB918(
    u128, s32, s32, s32, s32, s32, s32, s32,
    f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, u128
);
void func_0056EE20(
    Moby *, s32, u128,
    f32, f32, f32, f32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32
);
void func_0056EDB8(Moby *);
void func_005F4F60(s32, s32, Moby *);
void func_00556320(Moby *);
void func_00565BD0(Moby *, s32);
void func_0056A5E8(Moby *, void *, s32, f32, f32);

/* Update of a destructible object: once its health is gone it spawns a blast, damage and debris
   and removes itself; until then it runs its hit reaction. */
void destructible_update(Moby *moby) {
    DestructiblePvars *vars;
    vars = moby->pvars;
    func_0057CA68(moby);
    if (vars->health <= 0.0f) {
        s32 spB0;
        s32 spB4;
        func_00556728(moby, &spB0, &spB4);
        func_003CB918(
            moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0,
            moby->f70 * 8.0f, 0.0f, 0.0f, 2.0f,
            0, 0, 0, 0, 0, 0, 0x00080800, 0,
            0x00388EF7, 0x63F7, 0x00407FFF, 0x20FF,
            0x8FFF, 0x003064FF, 0x7F60A0FF, 0x280000FF,
            0x003064FF, 0, 0, 0, zero_vector
        );
        func_0056EE20(
            moby, spB0, 0, 3.0f, 6.0f, 3.0f,
            6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0xFF,
            0xB4, 0, 0, 0x23, 0, 3,
            0, 0
        );
        func_0056EDB8(moby);
        func_005F4F60(0, 0, moby);
        func_00556320(moby);
    } else {
        func_00565BD0(moby, 0);
        func_0056A5E8(moby, &vars->fF0, 0, 0.03f, 0.3f);
    }
}
