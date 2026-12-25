#include "common.h"
#include "names/game.h"
extern void func_0049C158(s32, s32, s32, s32);
extern void gui_element_set_color(s32, u32);

static inline u32 address(u32 base, u32 offset)
{
    return base + offset;
}

/* Attaches the highlight box to a message box button and colors its text as selected. */
void func_0049E5B0(s32 context, s32 button)
{
    func_0049C158(context, 3, ((u32)context << 6) + address((u32)button << 1, 0x130005), 0);
    gui_element_set_color(((u32)context << 6) + address((u32)button << 1, 0x130006), 0x80D0D0D0U);
}
