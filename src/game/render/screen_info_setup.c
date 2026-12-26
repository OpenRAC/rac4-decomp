/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x150];
    s16 width;
    s16 height;
} Display;

typedef struct {
    s32 width;
    s32 height;
    s32 halfWidth;
    s32 halfHeight;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
} Screen;

typedef struct {
    u8 pad0[0xA0];
    f32 near_clip;
    f32 far_clip;
    u8 padA8[8];
    f32 field_of_view;
    u8 padB4[0xEC];
    vu0_q f1A0;
    u8 pad1B0[0x60];
    f32 half_width;
    f32 half_height;
    f32 f218;
    f32 f21C;
    u8 pad220[8];
    f32 near_fog_distance;
    f32 far_fog_distance;
    u8 pad230[8];
    f32 near_fog_intensity;
    f32 far_fog_intensity;
    s32 scissor_left;
    s32 scissor_right;
    s32 scissor_top;
    s32 scissor_bottom;
    u8 pad250[0x18];
    s32 f268;
} ViewRenderParams;

extern Display display_settings;
extern Screen screen_info;
extern ViewRenderParams view_render_params;
extern void screen_info_update_pixel_size(void);

/* Joins the halves of a vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Sets the screen's size and edges and the view's limits from the display's size. */
void screen_info_setup(void) {
    s16 width = display_settings.width;
    s16 height = display_settings.height;
    s32 halfWidth = width >> 1;
    s32 halfHeight = height >> 1;

    screen_info.width = width;
    screen_info.height = height;
    screen_info.halfWidth = halfWidth;
    screen_info.halfHeight = halfHeight;
    screen_info.left = (2048 - halfWidth) << 4;
    screen_info.top = (2048 - halfHeight) << 4;
    screen_info.right = (halfWidth + 2048) << 4;
    screen_info.bottom = (halfHeight + 2048) << 4;
    screen_info_update_pixel_size();
    view_render_params.near_clip = 32.0f;
    view_render_params.far_clip = 1048576.0f;
    view_render_params.field_of_view = 0.62f;
    view_render_params.f1A0 = vu0_set_xy(view_render_params.f1A0, join(vu0_pair_const_q(0x45000000, 0x45000000), vu0_pair_const_q(0, 0)));
    view_render_params.half_width = (f32)display_settings.width * 0.5f;
    view_render_params.half_height = (f32)display_settings.height * 0.5f;
    view_render_params.f218 = view_render_params.half_width * 4.0f;
    view_render_params.f21C = view_render_params.half_height * 4.0f;
    view_render_params.near_fog_distance = 0.0f;
    view_render_params.far_fog_distance = 524288.0f;
    view_render_params.near_fog_intensity = 255.0f;
    view_render_params.far_fog_intensity = 0.0f;
    view_render_params.scissor_left = 0;
    view_render_params.scissor_right = screen_info.width - 1;
    view_render_params.scissor_top = 0;
    view_render_params.scissor_bottom = screen_info.height - 1;
    view_render_params.f268 = 0;
}
