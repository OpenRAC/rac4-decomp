/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Anchor;

typedef struct {
    u8 pad0[0x74];
    s32 frame;
    u8 pad78[0x178];
    Anchor *anchor;
} Screen;

extern Screen scripted_scene;
extern s32 draw_callbacks;
extern s32 D_00222B20;
extern void scene_drifting_quad_draw(void);
extern void callback_list_append(void *, void (*)(void), void *);
extern void effect_spawn_spark_burst(void *, vu0_q, vu0_q, s32, f32, f32, f32, s32, s32, s32, s32);

/* Early on it queues the draw callback, and between frames 0x580 and 0x597 it draws a burst at the anchor. */
void scene_anchor_spark_burst_timed(void) {
    if (scripted_scene.frame < 0x5C8) {
        callback_list_append(&draw_callbacks, scene_drifting_quad_draw, 0);
    }
    if ((u32)(scripted_scene.frame - 0x580) < 0x18) {
        vu0_q offset_xy = vu0_xy_const(0xBF000000, 0xBF8CCCCD);
        vu0_q position = vu0_add_xyz(scripted_scene.anchor->position, vu0_join(offset_xy, vu0_z_const(0x3FB33333)));
        vu0_q speed_xy = vu0_xy_const(0x3D23D70A, 0x3D23D70A);

        effect_spawn_spark_burst(&D_00222B20, position, vu0_join(speed_xy, vu0_z_const(0x3D23D70A)), 8, 0.05f, 0.016666668f, 0.0f, 15, 30, 0x00FF1010, 0);
    }
}
