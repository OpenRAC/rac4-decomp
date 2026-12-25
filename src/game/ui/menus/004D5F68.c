#include "common.h"
#include "names/game.h"

s32 gui_context_current(void);
void func_0049C4B0(s32, s32, s32, s32);
void func_004D64A0(void);
void func_0049B0D8(s32);
extern u8 D_31D100[];
extern s32 D_221AD8;

// Reset the entry `gui_context_current` returns (its +4 word in the 0x528-byte table at
// D_31D100) and run the three follow-up calls for it.
void func_004D5F68(void) {
    s32 index = gui_context_current();
    u8 *base = D_31D100;
    *(s32 *)(base + index * 0x528 + 4) = 0;
    func_0049C4B0(index, 0, D_221AD8, 0);
    func_004D64A0();
    func_0049B0D8(index);
}
