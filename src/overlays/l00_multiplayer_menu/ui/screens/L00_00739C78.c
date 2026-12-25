#include "common.h"
#include "names/level_00.h"

extern void func_00739E80(void *, s32, s32);
extern s32 func_L00_005C9F50(s32);
extern s32 func_L00_00719C68(s32, s32, void *, s32, s32, void *, s32);
extern s32 mp_menu_manager;
extern void func_L00_00719EE8(void);

// Call the vtable method at +0x140, let func_L00_00719C68 choose among entries at +0xD04 (text id 0x1648), pass the match to func_00739E80, set flag at +0x838.
void func_L00_00739C78(void *object) {
    s32 owner;
    u8 *items;
    s32 choice;
    ((void (**)(void *))(*(u8 **)((u8 *)object + 0x58) + 0x140))[0](object);
    items = (u8 *)object + 0xD04;
    owner = mp_menu_manager;
    choice = func_L00_00719C68(owner, func_L00_005C9F50(0x1648), items, *(s32 *)((u8 *)object + 0x840), 0, func_L00_00719EE8, 1);
    if (choice >= 0) {
        func_00739E80(object, *(s32 *)((u8 *)object + (choice << 2) + 0x844), *(s32 *)(items + (choice << 2)));
    }
    *(u8 *)((u8 *)object + 0x838) = 1;
}
