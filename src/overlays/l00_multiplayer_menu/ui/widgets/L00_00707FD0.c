/* cflags: @divpad -O2 -G8 -fopt-stack */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_L00_00707F28(void);
extern void func_L00_0061E1B0(void);
extern void memcard_update(void);
extern void func_00464B60(void);
extern void func_004E7830(s32);
extern s32 sce_gs_sync_v(s32);
extern void func_00448960(void);
extern s32 func_00157F98(void);
extern void func_L00_005B2BD0(void);
extern void func_004E7450(u8 *);
extern void func_00448C68(s32);
extern void func_L00_005AEA40(s32);
extern void func_00448788(void);
extern void func_00454338(void);
extern void func_00496A78(s32);
extern void func_L00_005AB748(void);
extern void func_00448D98(void);
extern void func_004E7708(void);
extern void func_004E7688(void);
extern void func_004596E0(void);
extern void func_004597B8(s32);
extern void gfx_put_draw_env(void);
extern void func_00490878(void);
extern void func_0015ADA8(void);
extern void usb_keyboard_poll(void);
extern void func_L00_0061E178(void);
extern s32 func_00496928(s32);
extern s32 func_004E0858(void);
extern void mp_lobby_update_requests(s32);

extern u8 D_001170D0[];
extern s32 D_00171D38[];
extern f32 D_002222C8;
extern u8 D_0021E6FA;
extern u64 D_0021DA00;
s32 D_002209A4 = 0;
u8 D_002209A2 = 0;
extern s32 frame_counter;
extern s32 level_frame_count;
extern s32 mp_session;
extern s32 D_0021DDA0;

/* Runs one frame of the menu: draws a step, times the frame from the timer, syncs and swaps the
   buffers, updates pads and sound. */
void func_L00_00707FD0(void) {
    D_002209A4++;
    func_L00_00707F28();
    func_L00_0061E1B0();
    frame_counter++;
    memcard_update();
    func_00464B60();
    func_004E7830(1);
    D_002222C8 = (f32)*(volatile u32 *)0x10000800 / (D_00171D38[0] != 0 ? 11520.0f : 9600.0f);
    sce_gs_sync_v(0);
    D_0021E6FA = 0;
    level_frame_count++;
    func_00448960();
    D_0021DA00 += *(volatile u32 *)0x10000800;
    *(volatile u32 *)0x10000800 = 0;
    D_0021DDA0 = 1;
    func_00157F98();
    func_L00_005B2BD0();
    func_004E7450(D_001170D0);
    func_00448C68(0);
    func_L00_005AEA40(0);
    func_00448788();
    func_00454338();
    func_00496A78(4);
    func_L00_005AB748();
    func_00448D98();
    func_004E7830(1);
    func_004E7708();
    func_004E7688();
    func_004596E0();
    func_004597B8(1);
    gfx_put_draw_env();
    func_00490878();
    if (D_002209A2) {
        func_0015ADA8();
    }
    usb_keyboard_poll();
    func_L00_0061E178();
    func_00496928(4);
    func_00496928(0);
    func_004E0858();
    if (D_002209A2 && mp_session) {
        mp_lobby_update_requests(mp_session);
    }
    D_002209A4--;
}
