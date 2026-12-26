#include "common.h"
#include "names/levels.h"

typedef struct S_arg0 S_arg0;
struct S_arg0 {
    char _p0[0x6A];
    u16 f6A;
    char _p6C[0x40];
    u8 *fAC;
};

s32 func_L00_005FC990(void *);
s32 cannon_boss_is_destroyed();
void joint_layer_update(f32, f32, void *, void *, s32);

/* Unless `cannon_boss_is_destroyed` reports true, advances the moby's frame timer and runs two further
   per-frame routines on it. */
void cannon_boss_update_animation(S_arg0 *moby) {
    u8 *vars;
    u16 timer;

    vars = moby->fAC;
    if (cannon_boss_is_destroyed() == 0) {
        timer = moby->f6A;
        if (timer <= 0xFFFEU) {
            moby->f6A = (u16) (timer + 1);
        }
        joint_layer_update(0.03f, 0.3f, moby, vars + 0x4A0, 2);
        func_L00_005FC990(moby);
    }
}
