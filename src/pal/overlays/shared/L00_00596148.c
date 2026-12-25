#include "common.h"
#include "pal/global_0021DE54.h"
#include "pal/message_queue.h"
#include "pal/card_state_001719C8.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern u8 D_L00_0021DDB4;
extern s32 game_frame_count, D_0021E724, frame_counter;
extern u8 D_0017123E[], D_00171E75[];
extern s32 D_0022218C, D_0022228C;
extern u16 D_001F73E4[];
u8 D_L00_0021E26D = 0;

extern void func_0045C598(s32, s32, void *);
extern s32 func_0047F568(s32, s32, s32, s32, u8 *);
extern const char *func_0045E850(s32);
extern void func_0049F4C8(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern void func_004492A8(s32);
extern void func_004E7990(s32, u64, s32);
extern s32 func_0045EB08(s32);
extern void screen_texture_draw(s32, s32, s32, s32, s32, s32);
extern s64 func_0045F440(s32);
extern void gfx_draw_rotated_sprite(f32, f32, f32, f32, s32, s32, u64, f32);
extern void func_00448D98(void);
extern s32 func_L00_005D6FC8(void);

/* Update the card activity notice, count its first display and draw its rotating icon. */
void func_L00_00596148(void)
{
    s32 period;

    if (D_L00_0021DDB4 && game_frame_count > 60) {
        if (!D_0021DE3C && D_0021E724 == -2 && frame_counter >= 2 && !D_0017123E[0]) {
            if (((u8 *)D_0021DE54)[0x550])
                func_0045C598(0x1758, 2, 0);
            else
                func_0045C598(0x194, 2, 0);
            D_L00_0021DDB4 = 0;
        }
        return;
    }
    if (((u32)(D_001719C8[0].f1C4 - 15) < 2 || D_001719C8[0].f1CC == 15) || D_0022218C) {
        if (D_001719C8[0].f1D4 || D_001719C8[0].f10) {
            D_001719C8[0].f1E4 = 0;
            D_0022218C = 0;
            return;
        }
        if (D_0022218C == -1) {
            if (!D_0021DE3C) {
                updateRecord(2035);
                D_0022218C = 0;
            }
            return;
        }
        if (!D_0021DE3C && !D_001F73E4[0]) {
            func_0047F568(4, 1, 2, 0, 0);
            D_0022218C = -1;
            return;
        }
        if ((u32)(D_0021DE3C - 3) < 2 && !message_records[2035].f0) {
            f32 timeout = 0.35f;
            if (D_00171E75[0] == 4) timeout = 0.4f;
            message_records[2035].f0++;
            D_L00_0021E26D = 1;
            func_0049F4C8(4, func_0045E850(0x3464), 0, 2, 0, 0, 1, timeout);
            return;
        }
        if (((u32)(D_001719C8[0].f1C4 - 15) < 2 || D_001719C8[0].f1CC == 15))
            D_0022218C = 25;
        else
            D_0022218C--;
        period = 55;

        func_004492A8(0);
        func_004E7990(0x47, 0x2004B, 0);
        if (D_L00_0021E26D) {
            s32 y = 172;
            f32 size;
            f32 angle, center;

            switch (D_00171E75[0]) {
            case 3: y = 200; break;
            case 4: y = 178; break;
            case 5: y = 190; break;
            }
            size = 272.0f;
            screen_texture_draw(func_0045EB08(30001), 223, y, 64, 64, 128);
            angle = (f32)(D_0022228C % 55) * -6.2831854820251465f / 55.0f;
            center = (f32)((y + 32) << 4);
            gfx_draw_rotated_sprite(4080.0f, center, size, size, 64, 64, func_0045F440(func_0045EB08(30002)), angle);
        } else {
            f32 size = 272.0f;
            f32 angle;
            screen_texture_draw(func_0045EB08(30001), 425, 250, 64, 64, 128);
            angle = (f32)(D_0022228C % period) * -6.2831854820251465f / (f32)period;
            gfx_draw_rotated_sprite(7312.0f, 4512.0f, size, size, 64, 64, func_0045F440(func_0045EB08(30002)), angle);
        }
        func_00448D98();
        if (func_L00_005D6FC8() == 3)
            D_0022218C = 0;
    } else {
        D_L00_0021E26D = 0;
    }
}
