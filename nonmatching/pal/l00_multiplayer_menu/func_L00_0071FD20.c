/* PAL SCES_532.85 near miss.
 * SIZE 332/328. A reload and extra move remain in the message table argument setup.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0071FD20 nonmatching/pal/l00_multiplayer_menu/func_L00_0071FD20.c --diff
 */
#include "common.h"
#include "pal/multiplayer_menu.h"

extern void *func_004A37A8(s32);
extern void func_004A3AF0(void *, s32, void *, s32 *);
extern void *func_L00_006A1198(s32);
extern void func_0050EE58(void *, void *);
extern void func_L00_006A0DB8(s32, s32);
extern void func_00506000(s32, s32);
extern u8 D_0036DED0[];
extern u8 D_003846D0[];
extern u8 D_0039AED0[];
extern s32 D_004D70E8[];

/* Submit one menu message in the mode selected by the caller. */
void func_L00_0071FD20(void *menu, s32 message, s32 mode, s32 flags, u32 extra) {
    u8 *data;
    void *handle;
    s32 *slot;
    void *temp;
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
    handle = func_004A37A8(mode);
    slot = D_004D70E8 + message;
    func_004A3AF0(handle, *slot, data, slot);
    handle = func_004A37A8(mode);
    vt = *(u8 **)((u8 *)handle + 4);
    fn = *(void (**)(void *, s32))(vt + 8);
    fn(handle, 0);
    field = *(s32 *)((u8 *)menu + 0x240);
    temp = func_L00_006A1198(field | flags);
    handle = func_004A37A8(mode);
    func_0050EE58(temp, handle);
    field = *(s32 *)((u8 *)menu + 0x240);
    func_L00_006A0DB8(field | flags, mode);
    field = *(s32 *)((u8 *)menu + 0x240);
    func_00506000(field | flags, 1);
    if (extra != 0xFFFFFFFF) {
        field = *(s32 *)((u8 *)menu + 0x240);
        func_00506000(field | (s32)extra, 0);
    }
}
