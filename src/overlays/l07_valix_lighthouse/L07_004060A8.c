/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad00[0x70];
    f32 f70;
    u8 pad74[0x4C];
    vu0_q fC0[3];
} Moby;

extern f32 D_0022248C;
extern s32 rand_below(s32);
extern vu0_q func_L01_0059EF68(Moby *, vu0_q, f32, f32, f32);
extern void lightning_bolt_random_draw(Moby *, vu0_q, vu0_q, f32, f32, f32, f32, f32, s32, s32, f32);

/* While the lights are low, throws a spark now and then from the top and the bottom of a lamp. The first call gets pos
 * before it is set, as on the disc (lq $a1, 0x0($sp)). */
void func_L07_004060A8(Moby *moby) {
    vu0_q pos[1];

    if (D_0022248C < 0.9f && rand_below(0xB) == 0) {
        u32 basis = (u32)moby->fC0;

        pos[0] = func_L01_0059EF68(moby, pos[0], 0.0f, 0.0f, moby->f70 * 6.5f);
        lightning_bolt_random_draw(moby, pos[0], *(vu0_q *)(basis + 0x20), moby->f70 * 550.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0.2f);
        pos[0] = func_L01_0059EF68(moby, pos[0], 0.0f, 0.0f, moby->f70 * 18.0f);
        lightning_bolt_random_draw(moby, pos[0], vu0_neg_xyz(*(vu0_q *)(basis + 0x20)), moby->f70 * 550.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0.2f);
    }
}
