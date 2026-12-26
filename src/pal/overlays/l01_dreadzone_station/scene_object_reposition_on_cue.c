/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Arena {
    u8 pad00[0x74];
    s32 frame;
    u8 pad78[0x1F8 - 0x78];
    u8 *object;
} Arena;

extern Arena scripted_scene;
extern vu0_q D_L01_0021E3D0;
extern vu0_q D_L01_0021E3F0;
vu0_q *D_L01_0021E3E0 = &D_L01_0021E3D0;
vu0_q *D_L01_0021E400 = &D_L01_0021E3F0;
s32 D_L01_0021E404 = 287;
s32 D_L01_0021E408[1] = {-1};

/* Once per frame of the scene: sets the object to five times its class's scale and moves it a step, by one vector up to a
 * given frame and by another after it. */
void scene_object_reposition_on_cue(void) {
    u8 *moby;
    vu0_q *step;

    if (scripted_scene.frame != D_L01_0021E408[0]) {
        D_L01_0021E408[0] = scripted_scene.frame;
        moby = scripted_scene.object;
        *(f32 *)(moby + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 5.0f;
        step = scripted_scene.frame < (D_L01_0021E404 * 5 + 2) / 6 ? D_L01_0021E3E0 : D_L01_0021E400;
        __asm__("lqc2 $vf1, %0\n\t"
                "lqc2 $vf2, %1\n\t"
                "vadd.xyz $vf1, $vf1, $vf2\n\t"
                "sqc2 $vf1, %0"
                : "+m"(*(vu0_q *)(moby + 0x10)) : "m"(*step) : "vf1", "vf2");
    }
}
