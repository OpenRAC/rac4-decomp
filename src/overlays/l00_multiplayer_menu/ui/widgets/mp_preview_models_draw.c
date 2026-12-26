/* cflags: -fno-sched-interblock @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x60 - 0x20];
    s32 color;
} Object;

extern u8 game_settings[];
f32 mp_preview_model_position_scale = 1.4f;
extern s32 level_frame_count[1];
extern s32 mp_preview_model_classes[2];
extern s32 mp_preview_color_indices[2];
extern vu0_q mp_preview_model_positions[];
extern s32 vehicle_color_table[];
extern Object *hud_moby_get(s32);
extern f32 math_sin(f32);
extern s32 color_mix(s32, s32, f32);
extern void gui_moby_animate_and_draw(Object *);
extern void moby_update_pose(Object *);
extern void moby_update_bounds(Object *);

/* A place with its x and y times a scale. */
static __inline__ vu0_q scaled(vu0_q v, const f32 *scale) {
    __asm__("vmulx.x %0, %0, %1x" : "+j"(v) : "j"(vu0_float_here(*scale)));
    __asm__("vmulx.y %0, %0, %1x" : "+j"(v) : "j"(vu0_float_here(*scale)));
    return v;
}

/* Where a wave with a period in frames stands now, as an angle from -pi to pi. */
static __inline__ f32 phase(s32 period) {
    return (level_frame_count[0] % period) / (f32)period * 2.0f * 3.1415927f - 3.1415927f;
}

/* Places the models of the player slots that are in use on the menu and lets each one's color pulse once in 120 frames
 * between all of it and a third of it. */
void mp_preview_models_draw(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (mp_preview_model_classes[i] != -1) {
            Object *object = hud_moby_get(i);

            if (object != 0) {
                s32 *color;
                s32 dark;
                f32 angle;

                if (game_settings[0xB3] != 0) {
                    object->position = scaled(mp_preview_model_positions[i], &mp_preview_model_position_scale);
                } else {
                    object->position = mp_preview_model_positions[i];
                }
                angle = phase(120);
                color = &vehicle_color_table[mp_preview_color_indices[i]];
                dark = *color / 3;
                object->color = color_mix(*color, dark, (math_sin(angle) + 1.0f) * 0.5f);
                gui_moby_animate_and_draw(object);
                moby_update_pose(object);
                moby_update_bounds(object);
            }
        }
    }
}
