/* cflags: -O1 -G8 -fschedule-insns -fschedule-insns2 */
#include "common.h"

extern void func_L00_0071BE28(void *, s32, u32);
extern void func_L00_0071B3C8(void *);
extern s32 func_L00_005C9F50(s32);
extern void func_L00_0070CD80(void *, s32);
extern void func_L00_0070CEB8(void *);
extern void func_L00_00770C70(void);
extern void func_L00_00770AD8(s32, void (*)(void));
extern s32 func_L00_00770BE8(s32);
extern char D_00220F70[], D_00220FA8[];
extern u8 *D_L00_002233A4;

#define child(offset) (*(u8 **)(menu + (offset)))
#define menu_mode(offset, mode) \
    obj = child(offset); \
    (*(void (**)(u8 *, s32, s32))(*(u8 **)(obj + 0x58) + 0x20))(obj, mode, 0)

/* Opens the lobby list screen: sets the widget states, rebuilds its member at 0xCC8, registers
   the list callback and requests a new list, and resets the paging counters. */
void func_L00_0072FE40(u8 *menu) {
    u8 *obj;
    u8 *vt;
    s32 text;
    s32 i = 0;
    void *items = menu + 0xCC8;
    s32 game_list;

    func_L00_0071BE28(menu, 0x21, 0xFFFFFFFF);
    func_L00_0071B3C8(menu);

    obj = child(0xFC);
    (*(void (**)(u8 *, const char *))(*(u8 **)(obj + 0x58) + 0xE8))(obj, D_00220F70);
    vt = *(u8 **)(child(0x104) + 0x58);
    text = func_L00_005C9F50(0xCD5);
    (*(void (**)(u8 *, s32))(vt + 0xE8))(child(0x104), text);

    menu_mode(0xB0, 1);
    menu_mode(0xB4, 1);
    menu_mode(0xB8, 1);
    menu_mode(0xBC, 1);
    menu_mode(0xC0, 1);
    menu_mode(0xC4, 1);
    menu_mode(0xC8, 1);
    menu_mode(0xCC, 1);
    menu_mode(0xD0, 1);
    menu_mode(0xD4, 1);
    menu_mode(0xD8, 1);
    menu_mode(0xDC, 1);
    menu_mode(0xE0, 1);
    menu_mode(0xE4, 1);
    menu_mode(0xE8, 1);
    menu_mode(0xEC, 1);
    menu_mode(0xF0, 1);
    menu_mode(0xF4, 1);
    menu_mode(0xF8, 1);
    menu_mode(0xFC, 2);
    obj = child(0x100);
    (*(void (**)(u8 *, s32))(*(u8 **)(obj + 0x58) + 0x54))(obj, 0);
    obj = child(0x100);
    (*(void (**)(u8 *, const char *))(*(u8 **)(obj + 0x58) + 0xE8))(obj, D_00220FA8);
    menu_mode(0x100, 2);
    menu_mode(0x104, 2);

    for (; i < 0x46; ++i) {
        func_L00_0070CD80(menu + 0xCC8, i);
    }
    func_L00_0070CEB8(items);

    game_list = D_L00_002233A4 != 0 ? *(s32 *)(D_L00_002233A4 + 0x44) : 0;
    func_L00_00770AD8(game_list, func_L00_00770C70);
    func_L00_00770BE8(game_list);
    menu[0x274] = 0;
    menu[0x112C] = 0;
    *(s32 *)(menu + 0xCBC) = 0;
    *(s32 *)(menu + 0xCC0) = 0;
    *(s32 *)(menu + 0xCC4) = 0;
}
