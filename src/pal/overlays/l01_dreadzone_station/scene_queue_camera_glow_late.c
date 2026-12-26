#include "common.h"
#include "pal/l01_callback_head.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 D_0023F774[];
extern f32 D_0023FFF0[];

extern void callback_list_append_pal(void *, void (*)(), s32);
extern f32 math_sin(f32);
extern f32 math_cos(f32);
extern void view_setup_projection(void);
extern void scene_camera_glow_square_draw();

// Once the counter D_0023F774 reaches 0xA8D: registers `scene_camera_glow_square_draw` with `callback_list_append_pal`
// on `draw_callbacks`, stores `math_sin`(0.225) / `math_cos`(0.225) in D_0023FFF0 and calls
// `view_setup_projection`.
void scene_queue_camera_glow_late(void) {
    f32 s;

    if (D_0023F774[0] >= 0xA8D) {
        callback_list_append_pal(&draw_callbacks, scene_camera_glow_square_draw, 0);
        s = math_sin(0.225f);
        D_0023FFF0[0] = s / math_cos(0.225f);
        view_setup_projection();
    }
}
