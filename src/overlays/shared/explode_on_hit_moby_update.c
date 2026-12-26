#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} Type1;
extern Type1 damage_queue_short[];
extern void func_L00_005DD4A0(void *);
extern s32 func_L00_005E8F08(void *o, s32 a, s32 b);
extern void func_L00_005F0A80(void *a0, s32 a1, u128 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, s32 s0, s32 s1, s32 s2, s32 s3);
extern s32 func_L00_0066D220(s32, s32, void *);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

// When the object's hit slot points back at it and the hit is accepted, spawns the effect and removes it.
void explode_on_hit_moby_update(u8 *moby) {
    s32 hit;

    if (moby[0x20] == 0) {
        moby_set_state_level(moby, 1, -1);
    }
    if (moby[0x2C] == 0xFF || (&damage_queue_short[0] + moby[0x2C])->moby != moby) {
        hit = 0;
    } else {
        hit = func_L00_005E8F08(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        func_L00_0066D220(0, 0, moby);
        func_L00_005F0A80(moby, -1, 0, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                      0, 3, 0, 0);
        func_L00_005DD4A0(moby);
    }
}
