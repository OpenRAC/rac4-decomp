#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x460];
    s32 use_second_fog;
    u8 pad464[0xC];
} Camera;

typedef struct {
    u8 pad0[0x228];
    f32 near_distance;
    f32 far_distance;
    u8 pad230[0x8];
    f32 near_intensity;
    f32 far_intensity;
    u8 pad240[0x10];
    s32 red;
    s32 green;
    s32 blue;
} ViewRenderParams;

extern Camera cameras[];
extern ViewRenderParams view_render_params;
extern u8 D_002207A4;
extern u8 D_002207A5;
extern u8 D_002207A6;
extern f32 D_002207A8;
extern f32 D_002207AC;
extern f32 D_002207B0;
extern f32 D_002207B4;
extern u8 fog_color_red;
extern u8 fog_color_green;
extern u8 fog_color_blue;
extern f32 fog_near_distance;
extern f32 fog_far_distance;
extern f32 fog_near_intensity;
extern f32 fog_far_intensity;
extern s32 D_002215F0__pal;
extern s32 D_00221340;
extern void view_setup_projection(void);

/* Loads the fog colour and ranges from one of two saved sets, picked by the camera's flag at +0x460. */
void view_load_fog_settings(s32 idx)
{
    Camera *c = &cameras[idx];

    if (c->use_second_fog != 0) {
        view_render_params.red = D_002207A4;
        view_render_params.green = D_002207A5;
        view_render_params.blue = D_002207A6;
        view_render_params.near_distance = D_002207A8;
        view_render_params.far_distance = D_002207AC;
        view_render_params.near_intensity = D_002207B0;
        view_render_params.far_intensity = D_002207B4;
        D_002215F0__pal = 0x40000;
    } else {
        view_render_params.red = fog_color_red;
        view_render_params.green = fog_color_green;
        view_render_params.blue = fog_color_blue;
        view_render_params.near_distance = fog_near_distance;
        view_render_params.far_distance = fog_far_distance;
        view_render_params.near_intensity = fog_near_intensity;
        view_render_params.far_intensity = fog_far_intensity;
        D_002215F0__pal = 0x7D0000;
    }
    view_setup_projection();
    D_00221340 = 0;
}
