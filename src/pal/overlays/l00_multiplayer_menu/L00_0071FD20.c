#include "pal/multiplayer_menu_items.h"

extern void *func_004A2A48(s32);
extern s32 func_004A2D90(void *, s32, s32);
extern s32 func_L00_0069D9B8(u32);
extern void func_0050DDC0(void *, s32);
extern s32 func_L00_0069D5D8(s32, u32);
extern s32 func_00506000(s32, s32);
extern u8 D_0036DED0[];
extern u8 D_003846D0[];
extern u8 D_0039AED0[];
extern s32 D_004D70E8[];

/* Submit one menu message in the mode selected by the caller. */
void func_L00_0071FD20(void *menu, s32 message, s32 mode, s32 flags, u32 extra) {
    u8 *data;
    void *handle;
    s32 *slot;
    s32 temp;
    u8 *vt;
    void (*fn)(void *, s32);
    s32 field;

    if (mode == 1) {
        goto mode1;
    }
    if (mode < 2) {
        return;
    }
    if (mode == 2) {
        goto mode2;
    }
    if (mode == 3) {
        goto mode3;
    }
    return;
mode1:
    data = D_0036DED0;
    goto join;
mode2:
    data = D_003846D0;
    goto join;
mode3:
    data = D_0039AED0;
join:
    handle = func_004A2A48(mode);
    slot = D_004D70E8 + message;
    func_004A2D90(handle, *slot, (s32)data);
    handle = func_004A2A48(mode);
    vt = *(u8 **)((u8 *)handle + 4);
    fn = *(void (**)(void *, s32))(vt + 8);
    fn(handle, 0);
    field = ((PalMultiplayerMenu *)menu)->f240;
    temp = func_L00_0069D9B8(field | flags);
    handle = func_004A2A48(mode);
    func_0050DDC0((void *)temp, (s32)handle);
    field = ((PalMultiplayerMenu *)menu)->f240;
    func_L00_0069D5D8(field | flags, mode);
    field = ((PalMultiplayerMenu *)menu)->f240;
    func_00506000(field | flags, 1);
    if (extra != 0xFFFFFFFF) {
        field = ((PalMultiplayerMenu *)menu)->f240;
        func_00506000(field | (s32)extra, 0);
    }
}
