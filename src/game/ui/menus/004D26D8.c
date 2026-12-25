#include "common.h"
#include "names/game.h"

extern void func_00499CE0(s32);
extern void func_004D2FF8(void);
extern s32 gui_context_current(void);
extern u8 D_31B6B0[];

// Reset the 0x1C-byte entry of D_31B6B0 for the index `gui_context_current` returns:
// clear +8, run func_004D2FF8, and release (func_00499CE0) and clear the
// handles at +0x14 and +0x18.
void func_004D26D8(void) {
    u8 *object = D_31B6B0 + gui_context_current() * 0x1C;
    *(s32 *)(object + 8) = 0;
    func_004D2FF8();
    if (*(s32 *)(object + 0x14) != 0) {
        func_00499CE0(*(s32 *)(object + 0x14));
        *(s32 *)(object + 0x14) = 0;
    }
    if (*(s32 *)(object + 0x18) != 0) {
        func_00499CE0(*(s32 *)(object + 0x18));
        *(s32 *)(object + 0x18) = 0;
    }
}
