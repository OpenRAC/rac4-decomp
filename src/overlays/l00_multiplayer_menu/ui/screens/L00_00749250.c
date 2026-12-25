#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_0071B550();
extern void func_L00_0071BA48(void *, u32);
extern void func_L00_007495A8();
extern void mp_profile_editor_set_preview_clip();
extern s32 func_L00_007647B0(s32 identifier);
extern void *mp_menu_manager;

/* Handles input on the list popup: up and down move the selection, confirm picks it and switches
   to screen 0x2A, back marks it canceled; other buttons go to the base handler. Returns 1 when
   the event is used up. */
s32 func_L00_00749250(void *menu, s32 button) {
    u8 *p = (u8 *)menu;
    mp_profile_editor_set_preview_clip(1, 0, 0x190, 0, 0x82);
    if (button == 1) {
        func_L00_007495A8(menu, -1);
        return 1;
    }
    if (button == 2) {
        func_L00_007495A8(menu, 1);
        return 1;
    }
    if (button == 7) {
        if (*(u8 *)(p + 0x674) != 0) {
            func_L00_007647B0(0xBB);
        }
        *(s32 *)((u8 *)mp_menu_manager + 0x118) = 0x2A;
        return 1;
    }
    if (button == 5) {
        if (*(u8 *)(p + 0x674) != 0) {
            func_L00_007647B0(0xBC);
        }
        *(u8 *)(p + 0x66C) = 1;
    }
    if (func_L00_0071B550(menu, button) != 0) {
        return 1;
    }
    if (*(s32 *)(p + 0x230) != -1) {
        void *o = *(void **)((u32)p + (*(s32 *)(p + 0x230) << 2) + 0xB0);
        func_L00_0071BA48(menu, (*(s32 (**)(void *))(*(u8 **)((u8 *)o + 0x58) + 0x44))(o));
    } else {
        func_L00_0071BA48(menu, 0xFFFFFFFF);
    }
    *(s32 *)(p + 0x670) = *(s32 *)(p + 0x230);
    return 0;
}
