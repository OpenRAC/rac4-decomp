/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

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

extern s32 is_online_game, pending_game_state, D_0021EDC0, split_screen_mode, D_0021EDCC;
extern s32 game_state, current_level, D_0021F2E4, D_0021F2E8, D_0021F2EC;
extern s32 D_0021FC90;
extern u8 *D_0021F2F0;
extern u8 D_0021EE19;
extern f32 D_0021EE0C, D_002211D0, D_002211D4;
extern s32 *hero_count_ptr;
extern s32 D_00241B00[];
extern f32 D_002372F0[];
extern State level_load_state;
extern Archive D_001C2040;
extern s16 D_0020694C[];
extern u32 D_00221E28;
extern u32 D_0023AB0C[];
extern s32 D_00171FC8[];

extern void func_004EAAE0(void *);
extern s32 memcard_screen_get_state(void);
extern void func_004D33C0(void);
extern void func_00459978(void);
extern void func_004E4FA0(void);
extern void func_004E5C10(void);
extern void func_0043A118(s32, s32, s32, f32, f32, f32, f32);
extern void func_00447BA8(void);
extern void func_004DCC38(void);
extern void func_004EAE88(void);
extern void func_00437E10(void);
extern void func_00437DF0(void);
extern void func_004E49D0(void);
extern void func_00496EA8(s32, s32);
extern void func_0047F538(s32);
extern s32 func_004598E0(void);
extern void func_004D3060(s32);
extern void func_004599F8(s32, s32);
extern void func_004E4DF0(s32);
extern void func_00489458(s32);
extern s32 func_00489C28(s32);
extern s32 func_004E2AF8(s32);
extern void func_004E7520(void);
extern s32 func_00163840(s32, u32, s32, s32, void *, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern void func_004E5638(s32);
extern void func_004DCBA8(s32, s32);
extern void func_004EABC8(void *);
extern void func_00437E18(void);
extern void func_004D38F8(s32);
extern void func_00437DD0(void);
extern s32 func_004494E8(s32, s32);

/* Finish the active mode and enter the requested one, waiting for the fade when necessary. */
void func_0047EFA8(void)
{
    s32 waiting;
    s32 i, id, fallback;
    f32 fade, target;

    if (!is_online_game)
        func_004EAAE0(0);
    D_0021EDC0 = game_state;
    if (pending_game_state == -2)
        return;
    if (D_0021F2E4 > 0) {
        D_0021F2E4--;
        return;
    }
    if (!is_online_game && !game_state)
        memcard_screen_get_state();
    switch (game_state) {
    case 0:
        break;
    case 3:
        if (pending_game_state != 4 || D_0021F2E8 == 7)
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
        func_004E5C10();
    reset:
        D_002372F0[0] = 0.62f;
        func_0043A118(0, 0, 3, 1.11002934f, 0.005f, 0.2f, 0.0f);
        func_00447BA8();
        break;
    case 7:
        func_004DCC38();
        break;
    case 8:
        func_004EAE88();
        break;
    case 10:
        func_00437E10();
        break;
    case 9:
        func_00437DF0();
        break;
    case 15:
        split_screen_mode = *hero_count_ptr - 1;
        func_004E49D0();
        func_00496EA8(current_level, D_00241B00[0]);
        break;
    case 16:
        break;
    }
    func_0047F538(10);
    waiting = 0;
    switch (pending_game_state) {
    case 3:
        if (is_online_game) {
            waiting = 0;
            break;
        }
        if (D_0021EDC0 != 4 || func_004598E0() == 7 ||
            (D_0021EDC0 == 4 && func_004598E0() == 10) || D_0021EE19)
            func_004D3060(D_0021F2E8);
    case 0:
        waiting = 0;
        break;
    case 4:
        func_004599F8(D_0021F2E8, D_0021F2EC);
        break;
    case 1:
        func_004E4DF0(D_0021F2EC);
        waiting = 0;
        break;
    case 2:
        if (game_state == 1 || game_state == 2)
            goto enter;
        if (!level_load_state.loaded) {
            level_load_state.loaded = 1;
            if (D_002211D0 > D_0021EE0C)
                D_0021EE0C = D_002211D0;
            func_00489458(0);
            func_00489C28(0);
            if (D_0021EE0C < 0.25f) {
                id = func_004E2AF8(D_0021F2E8);
                if (D_001C2040.rows[id].offsets[1] > 0) {
                    if (D_0020694C[0])
                        func_00489C28(1);
                    func_004E7520();
                    D_00221E28 -= 4096;
                    func_00163840(0, D_0023AB0C[0] + D_00221E28, D_001C2040.rows[id].offsets[0] + D_001C2040.base,
                                  1, &D_001C2040.header, 0, 0);
                }
            }
        }
        target = 1.1f;
        math_approach(&D_0021EE0C, target, 0.050000004f);
        fade = D_0021EE0C < 1.0f ? D_0021EE0C : 1.0f;
        D_002211D0 = fade;
        D_002211D4 = fade;
        for (i = 5; i >= 0; i--)
            D_00171FC8[i] = (s32)((1.0f - fade) * 1024.0f);
        if (D_0021EE0C >= target) {
            D_0021EE0C = 1.0f;
            if (split_screen_mode) {
                D_0021EDCC = 0;
                waiting = 1;
            } else {
                func_004E5638(D_0021F2E8);
                waiting = 0;
            }
        } else {
            waiting = 1;
        }
        break;
    enter:
        func_004E5638(D_0021F2E8);
        break;
    case 7:
        fallback = D_0021FC90;
        id = D_0021F2E8;
        if (!id)
            id = fallback;
        func_004DCBA8(id, D_0021F2EC);
        break;
    case 8:
        func_004EABC8(0);
        break;
    case 10:
        func_00437E18();
        break;
    case 16:
        func_004D38F8(D_0021F2E8);
        break;
    case 9:
        func_00437DD0();
        break;
    case 15:
        func_004494E8(2, 0);
        break;
    }
    if (!waiting) {
        if (D_0021F2F0)
            *D_0021F2F0 = 1;
        game_state = pending_game_state;
        pending_game_state = -2;
        D_0021F2F0 = 0;
    }
}
