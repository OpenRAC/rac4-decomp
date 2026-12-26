#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern void func_L00_005DE048(u8 *, s32, u128 *);
extern void cannon_boss_joint_glow_draw(u128, f32);

/* Gets a quadword from func_L00_005DE048 for the moby and passes it to `cannon_boss_joint_glow_draw` with
   1.0. */
void cannon_boss_draw_joint_glow(u8 *moby) {
    u128 buf;

    func_L00_005DE048(moby, 0, &buf);
    cannon_boss_joint_glow_draw(buf, 1.0f);
}
