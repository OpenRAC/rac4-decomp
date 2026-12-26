#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct { long long v; } Vector;
extern void moby_joint_world_position(u8 *a0, s32 a1, Vector *a2);
extern void flare_draw_flickering(Vector *a0, s32 a1, s32 a2);
extern void draw_lightning_bolt(Vector a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);

/* from rac3-decomp's func_L13_003C5E20 */
void tyhrranoid_missile_trail_draw(u8 *a0) {
    Vector buf;
    u8 *s0;
    if (a0 != 0 && a0[32] != 254 && a0[32] != 253) {
        s0 = *(u8 **)(a0 + 172);
        if (s0 != 0) {
            moby_joint_world_position(a0, 0, &buf);
            flare_draw_flickering(&buf, 0x103080, 0);
            draw_lightning_bolt(buf, s0 + 48, 0x103080, 4, 0.0f, 0.25f);
        }
    }
}
