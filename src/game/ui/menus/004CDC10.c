#include "common.h"
#include "names/game.h"

extern s32 D_221940;
extern u8 D_30ECC0[];
extern void func_00499CE0(s32);
extern void func_0049B0D8(s32);
extern void func_0049C4B0(s32, s32, s32, s32);
extern void func_004CE3F0(void);
extern s32 gui_context_current(void);

// Tear down the entry for the current owner (`gui_context_current`): reset its +8 word,
// run func_0049C4B0 with the key D_221940, run func_004CE3F0, release
// (func_00499CE0) and clear its handles at +0xC, +0x10 and +0x14, then run
// func_0049B0D8.
void func_004CDC10(void) {
    s32 index = gui_context_current();
    s32 *state = (s32 *)(D_30ECC0 + index * 0x280);
    state[2] = 0;
    func_0049C4B0(index, 0, D_221940, 0);
    func_004CE3F0();
    if (state[3] != 0) {
        func_00499CE0(state[3]);
        state[3] = 0;
    }
    if (state[4] != 0) {
        func_00499CE0(state[4]);
        state[4] = 0;
    }
    if (state[5] != 0) {
        func_00499CE0(state[5]);
        state[5] = 0;
    }
    func_0049B0D8(index);
}
