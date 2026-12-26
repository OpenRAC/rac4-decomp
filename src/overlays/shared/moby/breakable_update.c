#include "common.h"
#include "names/level_06.h"
#include "names/levels.h"

extern void func_L00_005DD4A0(void *);
extern s32 func_L00_005E60D0(s32, s32);
extern void func_L00_005E75B0(void *, s32, s32, f32);
extern s32 func_L00_005E8F08(void *, s32, s32);
extern s32 func_L00_0066D220(s32, s32, void *);
extern void moby_set_state_level(void *, s32, s32);
extern void moby_spawn_copy(void *, s32, s32);

typedef struct {
    u8 pad0[0x3C];
    void *owner;
} Slot;

extern Slot damage_queue[];

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x2C - 0x21];
    u8 slot;
} Obj;

/* Sets the moby up with a sound or animation, then in state 1 when it takes a hit plays an
   effect, spawns a copy of class 0x26CC and deletes itself. */
void breakable_update(Obj *moby) {
    s32 hit;
    f32 f;

    switch (moby->state) {
    case 0:
        f = func_L00_005E60D0(0, 0x13);
        func_L00_005E75B0(moby, 2, func_L00_005E60D0(0, 0x13), f);
        moby_set_state_level(moby, 1, -1);
        break;
    case 1:
        if (moby->slot == 0xFF || (damage_queue + moby->slot)->owner != moby) {
            hit = 0;
        } else {
            hit = func_L00_005E8F08(moby, 0x0FFFFFFF, 0);
        }
        if (hit) {
            func_L00_0066D220(0, 0, moby);
            moby_spawn_copy(moby, 0x26CC, 0);
            func_L00_005DD4A0(moby);
        }
        break;
    }
}
