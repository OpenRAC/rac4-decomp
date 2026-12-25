#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct State {
    u8 p0[0x1C4];
    s32 screen;
    s32 p1C8;
    s32 menu;
} State;
extern State memcard_state;
extern s32 D_0022108C, D_0021DA78, frame_counter;
f32 screen_fade_amount = 0.0f;
extern void func_00448C68(s32);
extern void func_004E7990(s32, u64, u64);
extern u64 func_00448F98(s32, s32);
extern void gfx_draw_sprite(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);
extern void gfx_draw_rotated_sprite(s32, s32, u64, f32, f32, f32, f32, f32);
extern void func_00448D98(void);
extern void func_00449BF8(s32, s32, s32, s32);
/* Draws the overlay over the screen: a busy icon with a turning part while a particular screen
   or menu is up, and for 30 frames after, then a black rectangle at the current fade amount. */
void screen_busy_icon_and_fade_draw(void)
{
    s32 spin_period;
    f32 angle;
    f32 size;
    if ((u32)memcard_state.screen - 15U <= 1U || memcard_state.menu == 15 || (D_0022108C != 0 && D_0021DA78 >= 0)) {
        func_00448C68(1);
        spin_period = 55;
        size = 272.0f;
        func_004E7990(0x42, 0x8000000044UL, 0);
        func_004E7990(0x47, 0x3004B, 0);
        gfx_draw_sprite(425, 250, 64, 64, 0, 0, 64, 64, 0x80808080UL, func_00448F98(3, 1));
        angle = (f32)(frame_counter % spin_period) * -6.2831854820251465f / (f32)spin_period;
        gfx_draw_rotated_sprite(64, 64, func_00448F98(4, 1), 7312.0f, 4512.0f, size, size, angle);
        func_00448D98();
        if ((u32)memcard_state.screen - 15U <= 1U || memcard_state.menu == 15)
            D_0022108C = 30;
        else
            D_0022108C = (s32)((u32)D_0022108C - 1U);
    }
    func_004E7990(0x42, 0x8000000044UL, 0);
    func_00449BF8(0, 0, 0, (s32)(screen_fade_amount * 128.0f));
}
