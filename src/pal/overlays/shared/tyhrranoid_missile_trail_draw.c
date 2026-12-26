#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void moby_joint_world_position_pal(u8 *a0, s32 a1, u8 *a2);
extern void flare_draw_flickering(u128 *a0, s32 a1, s32 a2);
extern void draw_lightning_bolt(u128 a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);

/* PAL: from rac3-decomp's func_L13_003C5E20 */
void tyhrranoid_missile_trail_draw(u8 *a0) {
    u128 buf;
    u8 *s0;
    if (a0 != 0 && a0[32] != 254 && a0[32] != 253) {
        s0 = *(u8 **)(a0 + 172);
        if (s0 != 0) {
            moby_joint_world_position_pal(a0, 0, (u8 *)&buf);
            flare_draw_flickering(&buf, 0x103080, 0);
            draw_lightning_bolt(buf, s0 + 48, 0x103080, 4, 0.0f, 0.25f);
        }
    }
}
