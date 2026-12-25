#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 is_online_game;
extern u8 D_0021EE98;
extern s32 D_002213E0;
extern s32 frame_counter;
extern s32 D_0021DAA0;
extern s32 D_00221428;
u8 D_002209F0 = 0;
u8 D_002209F1 = 0;
u8 D_00220A14 = 0;
u8 D_00220A15 = 0;
s32 pending_tip_id = 0;

void func_00469B80(s32, s32);
void func_00161D00(void);
void func_0015ADC8(void);
void func_004F4BE0(void);
s32 level_change_begin(void);
void func_004E8630(void);
void func_004E85B0(void);
void func_00459EF8(void);
void func_004F64A8(void);
void func_00459FD0(s32);
void gfx_put_draw_env(void);
void func_00459CE0(s32);
void func_00448D60(void);
void func_00491360(void);
s32 func_004F4868(s32);
void occlusion_update(void);
void func_004F4618(s32);
void memcard_update(void);
void func_004653A0(void);
void func_004E8758(s32);
s32 sce_gs_sync_v(s32);
s32 func_00463F08(void);
void func_00449B28(s32, s32);
void func_004F5428(void);

// Add PAL C for func_004F55C0
s32 func_004F55C0(void) {
    s32 done;

    if (is_online_game != 1 && D_0021EE98 == 0) {
        func_00469B80(0, D_002213E0);
    }
    if (is_online_game == 1) {
        func_00161D00();
        func_0015ADC8();
    }
    if (D_002213E0 < 0) {
        func_004F4BE0();
        return 1;
    }
    if (is_online_game == 1) {
        func_00161D00();
        func_0015ADC8();
    }
    level_change_begin();
    if (is_online_game == 1) {
        func_00161D00();
        func_0015ADC8();
    }
    D_002209F0 = 0;
    D_002209F1 = 0;
    do {
        func_004E8630();
        func_004E85B0();
        func_00459EF8();
        if (D_00220A14 != 0) {
            func_004F64A8();
        } else {
            func_00459FD0(1);
        }
        gfx_put_draw_env();
        func_00459CE0(0);
        func_00448D60();
        func_00491360();
        if (is_online_game == 1) {
            func_00161D00();
            func_0015ADC8();
        }
        done = func_004F4868(D_002209F0);
        D_00221428 = 0;
        occlusion_update();
        func_004F4618(D_002209F0);
        memcard_update();
        func_004653A0();
        func_004E8758(1);
        sce_gs_sync_v(0);
        frame_counter++;
        if (pending_tip_id == 0) {
            D_002209F1 = func_00463F08() != 0;
        }
        D_002209F0 = D_0021DAA0 >= 10;
    } while (done == 0);
    if (is_online_game == 1) {
        func_00161D00();
        func_0015ADC8();
    }
    if (D_00220A15 == 0) {
        func_00449B28(5, 0);
    }
    if (is_online_game == 1) {
        func_00161D00();
        func_0015ADC8();
    }
    func_004F5428();
    return 1;
}
