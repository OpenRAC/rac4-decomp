/* cflags: @divpad */
#include "common.h"
#include "pal/display_00206AC0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern Display display_settings;

typedef struct DistortionBlast {
    s16 frames_left;
    s16 duration;
    s16 flash_frames_left;
    s16 pad06;
    f32 start_size;
    f32 end_size;
    u8 pad10[8];
    s32 distort;
    s32 flash;
} DistortionBlast;

extern s32 quad_corners;
extern void gs_set_register_cached(u64, s64, s64, u64);
extern void draw_screen_rect(s32, s32, s32, s32, u64);
extern void distortion_quad_draw(void *, s32, f32, f32, f32, f32, f32, s32);

/* Draws a blast's distortion quad, growing from one size to another over the first ten frames
   and again during frames 46 to 49 of the countdown; in the first two frames it can also flash
   the whole screen. */
void distortion_blast_draw(u8 *moby) {
    DistortionBlast *blast;
    s32 elapsed;
    f32 t;

    blast = *(DistortionBlast **)(moby + 0xAC);
    if (blast->duration - blast->frames_left < 2 && blast->flash_frames_left != 0 && blast->flash != 0) {
        gs_set_register_cached((u64)&quad_corners, 66, 72, 0);
        draw_screen_rect(0, display_settings.height, 0, display_settings.width, (s32)0x80808080);
    }
    if (blast->distort != 0) {
        elapsed = blast->duration - blast->frames_left;
        if (elapsed < 10) {
            f32 ramp = (f32)elapsed / 10.0f;
            distortion_quad_draw(moby + 0x10, 0x3B, blast->start_size + (blast->end_size - blast->start_size) * ramp, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((u16)(blast->frames_left - 0x2E) < 4) {
            f32 late_ramp = (f32)(blast->frames_left - 0x2D) / 10.0f;
            distortion_quad_draw(moby + 0x10, 0x3B, blast->start_size + (blast->end_size - blast->start_size) * late_ramp, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
}
