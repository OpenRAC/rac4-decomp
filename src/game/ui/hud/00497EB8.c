#include "common.h"
#include "names/game_data.h"

extern s32 func_00437DC8(void);
extern void func_0047F548(s32);
extern void func_0047F568(s32, s32, s32, s32, s32);
extern void func_00497938(s32, s32);
extern s32 func_00497958(s32 arg0);
extern void func_00497CB0(s32 index);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern u8 D_0021EE18;
extern u8 D_2F32B8[];

/* Sets the UI mode of a player (only player 0 unless the game mode is 1) and runs the handler
   for the new mode; does nothing when the record already holds it. Mode 2 also calls the
   func_0047F568 and func_0047F548 pair offline. */
void func_00497EB8(s32 player, s32 mode) {
    s32 index = ((is_online_game ^ 1) == 0) ? player : 0;
    s32 one = 1;

    if (*(s32 *)(D_2F32B8 + index * 0x54) == mode &&
        *(s32 *)(D_2F32B8 + index * 0x54 + 4) == mode) {
        return;
    }
    if (is_online_game == 0 && D_0021EDD8 == one) {
        if (mode == D_0021EDD8) {
            func_00497938(1, 1);
            func_00497CB0(1);
        } else if (func_00497958(1) != 0) {
            func_00497938(1, 0);
            func_00497CB0(1);
        }
    }
    if (D_0021EE18 == 0 && is_online_game != 1 && mode == 2) {
        func_0047F568(3, 1, 1, 0, 0);
        func_0047F548(func_00437DC8() != 0);
    }
    func_00497938(index, mode);
    func_00497CB0(index);
}
