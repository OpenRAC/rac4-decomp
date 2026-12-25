/* cflags: -mvu0-use-vf0-vf11 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_004E7830(s32);
extern s32 sce_gs_sync_v(s32);
extern void func_004E7638(void);
extern void func_004E0858(void);
extern void gfx_put_draw_env(void);
extern void func_004594C8(s32);
extern void func_004596E0(void);
extern void func_004E7990(s32, u64, s32);
extern void func_004E7708(void);
extern void func_004E7688(void);
extern s32 frame_counter;
extern u32 *display_list_cursor;
extern u64 D_00171340[];
extern s32 D_00171FC8[];

/* Fades the screen to black over the given number of frames, then presents one more frame. */
void func_004494E8(s32 frames, s32 fadeSound)
{
    s32 i;
    s32 step;
    s32 j;
    s32 alpha;

    func_004E7830(1);
    sce_gs_sync_v(0);
    frame_counter = frame_counter + 1;
    func_004E7638();
    step = 1024 / frames;
    for (i = frames - 1; i >= 0; i--) {
        if (fadeSound) {
            for (j = 0; j < 6; j++) {
                D_00171FC8[j] = D_00171FC8[j] - step > -1 ? D_00171FC8[j] - step : 0;
            }
            func_004E0858();
        }
        gfx_put_draw_env();
        func_004594C8(1);
        func_004596E0();
        func_004E7990(0x42, 0x8000000044UL, 0);
        alpha = (i << 7) / (i + 1);
        func_004E7990(1, (u64)(0x80 - alpha) << 24, 0);
        display_list_cursor[0] = 0x30000014;
        display_list_cursor[1] = (u32)D_00171340;
        display_list_cursor[2] = 0;
        display_list_cursor[3] = 0x50000014;
        display_list_cursor = display_list_cursor + 4;
        func_004E7830(1);
        sce_gs_sync_v(0);
        frame_counter = frame_counter + 1;
        func_004E7708();
        func_004E7688();
    }
    func_004E7830(1);
    sce_gs_sync_v(0);
    frame_counter = frame_counter + 1;
    func_004E7638();
    gfx_put_draw_env();
    func_004594C8(1);
}
