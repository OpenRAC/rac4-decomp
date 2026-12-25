#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/resident_data.h"

extern s32 D_0021E728;
extern u8 D_00171E6B[];
f32 D_0021E260 = 0;
extern u8 split_screen_image_buffer[];
extern s32 screen_info[];
extern u32 D_004CF2D8[];
extern f32 D_00222290;
extern f32 D_00222294;

extern void func_004492A8(s32);
extern void func_L00_005AFA40(s32);
extern void func_00448DC8(void);
extern void func_004E88B8(s32, u64, s32);
extern u32 func_004993A8(f32 *, u32, f32, u32);
extern s32 func_00464FB8(void *);
extern s32 func_004490A8(s32);
extern f32 *func_00449060(s32);
extern s32 func_00499688(s32);
extern void quad_corners_from_rect(void *, f32, f32, f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern void func_0044BD28(void *, u32, s32);
extern void func_0044A540(s32, s32, s32, s32, u64);
extern void func_00454B50(void);
extern void func_004976D0(s32);
extern void func_004493D8(void);

/* Draws the split-screen overlay after the views: for layout 1 the horizontal divider and, when
   a flag is set, pictures tinted in each player's color with a pulse; for layouts 2 and 3 the
   horizontal and vertical dividers, with a picture in the unused quarter in layout 2. */
void func_L00_00594AC8(void) {
    u8 quad[0x20];
    u32 pulse_color;
    s32 picture;
    s32 glow_picture;
    f32 *viewport;
    u32 player_color;
    s32 empty_picture;

    func_004492A8(0);
    func_L00_005AFA40(0);
    func_00448DC8();
    func_004E88B8(0x47, 0x33001, 0);
    if (D_0021E728 == 1) {
        if (D_00171E6B[0] != 0) {
            pulse_color = func_004993A8(&D_0021E260, 0x80404040, 0.01f, 0xA0D0D0D0);
            picture = func_00464FB8(split_screen_image_buffer);
            glow_picture = func_00464FB8(split_screen_image_buffer + 0x4800);
            viewport = func_00449060(func_004490A8(0));
            player_color = D_004CF2D8[func_00499688(0)] | 0x80000000;
            quad_corners_from_rect(quad, viewport[1] * (f32)screen_info[0], 0.0f, (f32)screen_info[0], (f32)(screen_info[1] >> 1));
            func_0044BD28(quad, func_00454480(player_color, -0x80000000, D_00222290), picture);
            func_0044BD28(quad, func_00454480(pulse_color, -0x80000000, D_00222290), glow_picture);
            viewport = func_00449060(func_004490A8(1));
            player_color = D_004CF2D8[func_00499688(1)] | 0x80000000;
            quad_corners_from_rect(quad, 0.0f, (f32)((screen_info[1] >> 1) + 1), viewport[0] * (f32)screen_info[0], (f32)screen_info[1]);
            func_0044BD28(quad, func_00454480(player_color, -0x80000000, D_00222294), picture);
            func_0044BD28(quad, func_00454480(pulse_color, -0x80000000, D_00222294), glow_picture);
        }
        func_0044A540(screen_info[1] >> 1, (screen_info[1] >> 1) + 1, 0, screen_info[0], 0x80000000);
    } else if (D_0021E728 == 2) {
        func_0044A540((screen_info[1] >> 1) - 1, screen_info[1] >> 1, 0, screen_info[0], 0x80000000);
        func_0044A540(0, screen_info[1], (screen_info[0] >> 1) - 1, screen_info[0] >> 1, 0x80000000);
        empty_picture = func_00464FB8(split_screen_image_buffer);
        quad_corners_from_rect(quad, (f32)(screen_info[0] >> 1), 0.0f, (f32)screen_info[0], (f32)((screen_info[1] >> 1) - 1));
        func_0044BD28(quad, 0x80808080, empty_picture);
    } else if (D_0021E728 == 3) {
        func_0044A540(0, screen_info[1], 0xFF, 0x100, 0x80000000);
        func_0044A540((screen_info[1] >> 1) - 1, screen_info[1] >> 1, 0, 0x200, 0x80000000);
    }
    func_00454B50();
    func_004976D0(4);
    func_004493D8();
}
