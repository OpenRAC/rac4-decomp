#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct State {
    u8 p0[0x1C4];
    s32 screen;
    s32 p1C8;
    s32 menu;
} State;
extern State D_001719C8;
extern s32 D_0022118C, D_0021DAF8, frame_counter;
f32 screen_fade_amount = 0.0f;
extern void func_004492A8(s32);
extern void func_004E88B8(s32, u64, u64);
extern u64 func_004495D8(s32, s32);
extern void gfx_draw_sprite(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);
extern void gfx_draw_rotated_sprite(f32, f32, f32, f32, s32, s32, u64, f32);
extern void func_004493D8(void);
extern void func_0044A2A0(s32, s32, s32, s32);
/* Draws the overlay over the screen: a busy icon with a turning part while a particular screen
   or menu is up, and for 25 frames after, then a black rectangle at the current fade amount. */
void screen_busy_icon_and_fade_draw(void)
{
    s32 spin_period;
    f32 angle;
    f32 size;
    if ((u32)D_001719C8.screen - 15U <= 1U || D_001719C8.menu == 15 || (D_0022118C != 0 && D_0021DAF8 >= 0)) {
        func_004492A8(1);
        spin_period = 55;
        size = 272.0f;
        func_004E88B8(0x42, 0x8000000044UL, 0);
        func_004E88B8(0x47, 0x3004B, 0);
        gfx_draw_sprite(425, 250, 64, 64, 0, 0, 64, 64, 0x80808080UL, func_004495D8(3, 1));
        angle = (f32)(frame_counter % spin_period) * -6.2831854820251465f / (f32)spin_period;
        gfx_draw_rotated_sprite(7312.0f, 4512.0f, size, size, 64, 64, func_004495D8(4, 1), angle);
        func_004493D8();
        if ((u32)D_001719C8.screen - 15U <= 1U || D_001719C8.menu == 15)
            D_0022118C = 25;
        else
            D_0022118C = (s32)((u32)D_0022118C - 1U);
    }
    func_004E88B8(0x42, 0x8000000044UL, 0);
    func_0044A2A0(0, 0, 0, (s32)(screen_fade_amount * 128.0f));
}

/* Sets the screen fade amount for a frame of a sequence: 1 at and outside its ends, ramping to 0
   over fadeIn frames and back over the last fadeOut frames. */
void screen_fade_update(s32 t, s32 end, s32 in, s32 out)
{
    --end;
    if (t <= 0 || t >= end)
        screen_fade_amount = 0.0f;
    else if (t <= in)
        screen_fade_amount = (f32)t / in;
    else if (t > end - out)
        screen_fade_amount = (f32)(end - t) / out;
    else
        screen_fade_amount = 1.0f;
    screen_fade_amount = 1.0f - screen_fade_amount;
}
