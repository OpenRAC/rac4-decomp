#include "common.h"
#include "names/levels.h"

extern void mp_widget_init(void *arg0, void *arg1);

// Copies setup values from arg1 into arg0 and calls two of arg0's virtual handlers.
void mp_choice_row_init(u8 *arg0, u8 *arg1) {
    mp_widget_init(arg0, arg1);
    *(s32 *)(arg0 + 0x5C) = *(s32 *)(arg1 + 0x40);
    *(s32 *)(arg0 + 0x60) = *(s32 *)(arg1 + 0x44);
    arg0[0x14A4] = 1;
    (*(void (**)())(*(u8 **)(arg0 + 0x58) + 0x80))(arg0, *(s32 *)(arg1 + 0x44), *(s32 *)(arg1 + 0x48));
    (*(void (**)())(*(u8 **)(arg0 + 0x58) + 0xA4))(arg0, *(s32 *)(arg1 + 0x4C));
}
