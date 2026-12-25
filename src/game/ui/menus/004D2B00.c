#include "common.h"
#include "names/game.h"

extern s32 gui_context_current(void);
extern u8 D_31B6B0[];

// Call the handler stored at +0x10 of the current owner's 0x1C-byte entry with argument 2.
void func_004D2B00(void) {
    u8 *entry = D_31B6B0 + gui_context_current() * 0x1C;
    (*(void (*)(s32))*(s32 *)(entry + 0x10))(2);
}
