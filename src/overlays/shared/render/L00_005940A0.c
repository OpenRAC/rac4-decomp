#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/resident_data.h"

extern s32 split_screen_layout;
extern u8 D_00171DEB[];
f32 D_0021E1E0 = 0;
extern u8 split_screen_image_buffer[];
extern s32 screen_info[];
extern u32 D_004CEFD8[];
extern f32 D_00222190;
extern f32 D_00222194;

extern void func_00448C68(s32);
extern void func_L00_005AEA40(s32);
extern void func_00448788(void);
extern void func_004E7990(s32, u64, s32);
extern u32 func_00498670(f32 *, u32, f32, u32);
extern s32 func_00464778(void *);
extern s32 func_00448A68(s32);
extern f32 *func_00448A20(s32);
extern s32 func_00498950(s32);
extern void quad_corners_from_rect(void *, f32, f32, f32, f32);
extern s32 color_mix(s32, s32, f32);
extern void func_0044B680(void *, u32, s32);
extern void draw_screen_rect(s32, s32, s32, s32, u64);
extern void func_00454338(void);
extern void func_00496A78(s32);
extern void func_00448D98(void);

/* Draws the split-screen overlay after the views: for layout 1 the horizontal divider and, when
   a flag is set, pictures tinted in each player's color with a pulse; for layouts 2 and 3 the
   horizontal and vertical dividers, with a picture in the unused quarter in layout 2. */
void func_L00_005940A0(void) {
    u8 quad[0x20];
    u32 pulse_color;
    s32 picture;
    s32 glow_picture;
    f32 *viewport;
    u32 player_color;
    s32 empty_picture;

    func_00448C68(0);
    func_L00_005AEA40(0);
    func_00448788();
    func_004E7990(0x47, 0x33001, 0);
    if (split_screen_layout == 1) {
        if (D_00171DEB[0] != 0) {
            pulse_color = func_00498670(&D_0021E1E0, 0x80404040, 0.01f, 0xA0D0D0D0);
            picture = func_00464778(split_screen_image_buffer);
            glow_picture = func_00464778(split_screen_image_buffer + 0x4800);
            viewport = func_00448A20(func_00448A68(0));
            player_color = D_004CEFD8[func_00498950(0)] | 0x80000000;
            quad_corners_from_rect(quad, viewport[1] * (f32)screen_info[0], 0.0f, (f32)screen_info[0], (f32)(screen_info[1] >> 1));
            func_0044B680(quad, color_mix(player_color, -0x80000000, D_00222190), picture);
            func_0044B680(quad, color_mix(pulse_color, -0x80000000, D_00222190), glow_picture);
            viewport = func_00448A20(func_00448A68(1));
            player_color = D_004CEFD8[func_00498950(1)] | 0x80000000;
            quad_corners_from_rect(quad, 0.0f, (f32)((screen_info[1] >> 1) + 1), viewport[0] * (f32)screen_info[0], (f32)screen_info[1]);
            func_0044B680(quad, color_mix(player_color, -0x80000000, D_00222194), picture);
            func_0044B680(quad, color_mix(pulse_color, -0x80000000, D_00222194), glow_picture);
        }
        draw_screen_rect(screen_info[1] >> 1, (screen_info[1] >> 1) + 1, 0, screen_info[0], 0x80000000);
    } else if (split_screen_layout == 2) {
        draw_screen_rect((screen_info[1] >> 1) - 1, screen_info[1] >> 1, 0, screen_info[0], 0x80000000);
        draw_screen_rect(0, screen_info[1], (screen_info[0] >> 1) - 1, screen_info[0] >> 1, 0x80000000);
        empty_picture = func_00464778(split_screen_image_buffer);
        quad_corners_from_rect(quad, (f32)(screen_info[0] >> 1), 0.0f, (f32)screen_info[0], (f32)((screen_info[1] >> 1) - 1));
        func_0044B680(quad, 0x80808080, empty_picture);
    } else if (split_screen_layout == 3) {
        draw_screen_rect(0, screen_info[1], 0xFF, 0x100, 0x80000000);
        draw_screen_rect((screen_info[1] >> 1) - 1, screen_info[1] >> 1, 0, 0x200, 0x80000000);
    }
    func_00454338();
    func_00496A78(4);
    func_00448D98();
}
