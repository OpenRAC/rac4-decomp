/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 offsets[83];
} Row;

typedef struct {
    u8 pad0[0xDAB8];
    s32 header, base;
    u8 padDAC0[0x30];
    Row rows[80];
} Archive;

typedef struct {
    u8 pad0[0x8E];
    s16 loaded;
} State;

extern s32 is_online_game, D_0021EE44, D_0021EE40, split_screen_mode, D_0021EE4C;
extern s32 D_0021DE3C, current_level, D_0021F364, D_0021F368, D_0021F36C;
extern s32 D_0021FD38;
extern u8 *D_0021F370;
extern u8 D_0021EE99;
extern f32 D_0021EE8C, D_002212D0, D_002212D4;
extern s32 *hero_count_ptr;
extern s32 D_00241C00[];
extern f32 D_002373F0[];
extern State level_load_state;
extern Archive D_001C20C0;
extern s16 D_002069D4[];
extern u32 D_00221F28;
extern u32 D_0023AC0C[];
extern s32 D_00172048[];

extern void func_004EAAE0(void *);
extern s32 memcard_screen_get_state(void);
extern void func_004D33C0(void);
extern void func_00459978(void);
extern void func_004E4FA0(void);
extern void func_004E6B38(void);
extern void func_0043A710(s32, s32, s32, f32, f32, f32, f32);
extern void func_004481E8(void);
extern void func_004DCC38(void);
extern void func_004EAE88(void);
extern void func_00438310(void);
extern void func_00437DF0(void);
extern void func_004E58F8(void);
extern void func_00497B00(s32, s32);
extern void func_0047FE68(s32);
extern s32 func_004598E0(void);
extern void func_004D3060(s32);
extern void func_0045A210(s32, s32);
extern void func_004E4DF0(s32);
extern void func_00489F10(s32);
extern s32 func_00489C28(s32);
extern s32 func_004E2AF8(s32);
extern void func_004E7520(void);
extern s32 func_00163840(s32, u32, s32, s32, void *, s32, s32);
extern f32 moby_random_points_in_volumes(f32 *, f32, f32);
extern void func_004E6560(s32);
extern void func_004DCBA8(s32, s32);
extern void func_004EBAF8(void *);
extern void func_00437E18(void);
extern void func_004D38F8(s32);
extern void func_004382D0(void);
extern s32 func_00449B28(s32, s32);

/* Finish the active mode and enter the requested one, waiting for the fade when necessary. */
void func_0047F8D8(void)
{
    s32 waiting;
    s32 i, id, fallback;
    f32 fade, target;

    if (!is_online_game)
        func_004EAAE0(0);
    D_0021EE40 = D_0021DE3C;
    if (D_0021EE44 == -2)
        return;
    if (D_0021F364 > 0) {
        D_0021F364--;
        return;
    }
    if (!is_online_game && !D_0021DE3C)
        memcard_screen_get_state();
    switch (D_0021DE3C) {
    case 0:
        break;
    case 3:
        if (D_0021EE44 != 4 || D_0021F368 == 7)
            func_004D33C0();
        break;
    case 4:
        func_00459978();
        break;
    case 1:
        func_004E4FA0();
        goto reset;
    case 2:
        if (is_online_game)
            break;
        func_004E6B38();
    reset:
        D_002373F0[0] = 0.62f;
        func_0043A710(0, 0, 3, 1.11002934f, 0.005f, 0.2f, 0.0f);
        func_004481E8();
        break;
    case 7:
        func_004DCC38();
        break;
    case 8:
        func_004EAE88();
        break;
    case 10:
        func_00438310();
        break;
    case 9:
        func_00437DF0();
        break;
    case 15:
        split_screen_mode = *hero_count_ptr - 1;
        func_004E58F8();
        func_00497B00(current_level, D_00241C00[0]);
        break;
    case 16:
        break;
    }
    func_0047FE68(10);
    waiting = 0;
    switch (D_0021EE44) {
    case 3:
        if (is_online_game) {
            waiting = 0;
            break;
        }
        if (D_0021EE40 != 4 || func_004598E0() == 7 ||
            (D_0021EE40 == 4 && func_004598E0() == 10) || D_0021EE99)
            func_004D3060(D_0021F368);
    case 0:
        waiting = 0;
        break;
    case 4:
        func_0045A210(D_0021F368, D_0021F36C);
        break;
    case 1:
        func_004E4DF0(D_0021F36C);
        waiting = 0;
        break;
    case 2:
        if (D_0021DE3C == 1 || D_0021DE3C == 2)
            goto enter;
        if (!level_load_state.loaded) {
            level_load_state.loaded = 1;
            if (D_002212D0 > D_0021EE8C)
                D_0021EE8C = D_002212D0;
            func_00489F10(0);
            func_00489C28(0);
            if (D_0021EE8C < 0.25f) {
                id = func_004E2AF8(D_0021F368);
                if (D_001C20C0.rows[id].offsets[1] > 0) {
                    if (D_002069D4[0])
                        func_00489C28(1);
                    func_004E7520();
                    D_00221F28 -= 4096;
                    func_00163840(0, D_0023AC0C[0] + D_00221F28, D_001C20C0.rows[id].offsets[0] + D_001C20C0.base,
                                  1, &D_001C20C0.header, 0, 0);
                }
            }
        }
        target = 1.12f;
        moby_random_points_in_volumes(&D_0021EE8C, target, 0.060000002f);
        fade = D_0021EE8C < 1.0f ? D_0021EE8C : 1.0f;
        D_002212D0 = fade;
        D_002212D4 = fade;
        for (i = 5; i >= 0; i--)
            D_00172048[i] = (s32)((1.0f - fade) * 1024.0f);
        if (D_0021EE8C >= target) {
            D_0021EE8C = 1.0f;
            if (split_screen_mode) {
                D_0021EE4C = 0;
                waiting = 1;
            } else {
                func_004E6560(D_0021F368);
                waiting = 0;
            }
        } else {
            waiting = 1;
        }
        break;
    enter:
        func_004E6560(D_0021F368);
        break;
    case 7:
        fallback = D_0021FD38;
        id = D_0021F368;
        if (!id)
            id = fallback;
        func_004DCBA8(id, D_0021F36C);
        break;
    case 8:
        func_004EBAF8(0);
        break;
    case 10:
        func_00437E18();
        break;
    case 16:
        func_004D38F8(D_0021F368);
        break;
    case 9:
        func_004382D0();
        break;
    case 15:
        func_00449B28(2, 0);
        break;
    }
    if (!waiting) {
        if (D_0021F370)
            *D_0021F370 = 1;
        D_0021DE3C = D_0021EE44;
        D_0021EE44 = -2;
        D_0021F370 = 0;
    }
}
