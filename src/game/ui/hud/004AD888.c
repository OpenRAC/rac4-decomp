#include "common.h"
#include "names/game.h"

extern s32 gui_context_current(void);
extern void func_004ADE58(s32);
extern void text_format_signed_number(void *, s32, s32);
extern s32 D_00171B40[];
extern s32 D_3091A0[];

/* Builds the current player's counter HUD, starts it at the current value and restarts its
   fade-in. */
void func_004AD888(void) {
    s32 offset;
    void *counter;
    s32 value;

    offset = gui_context_current() * 0x50;
    counter = (void *)((char *)D_3091A0 + offset);

    func_004ADE58(0x50);

    value = D_00171B40[0];
    *(s32 *)((char *)counter + 0x28) = value;
    *(s32 *)((char *)counter + 0x2C) = value;

    text_format_signed_number((void *)((char *)counter + 8), value, 0);

    *(s32 *)counter = 0;
}
