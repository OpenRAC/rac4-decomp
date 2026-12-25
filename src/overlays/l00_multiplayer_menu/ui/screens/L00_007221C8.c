#include "common.h"
#include "names/core.h"
#include "names/level_00.h"

extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern s32 func_L00_00719B80(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_0071B550(void *, s32);
extern s32 func_L00_00722348(u8 *);
extern void func_L00_007223F0(u8 *);
extern s32 func_L00_007683F8(u8 *, s32);
extern s32 func_L00_007685D8(u8 *, s32, u8 *);
extern s64 func_L00_007687A8(u8 *, s32);

extern u8 *mp_menu_manager;
extern u8 D_00220E70[];
extern u8 *mp_session;

// Handle the menu input and apply the resulting text action once.
s32 func_L00_007221C8(u8 *arg0, s32 arg1) {
    u8 *table = *(u8 **)(mp_session + 0x3C);
    u8 *obj;
    char text[0xC8];

    if (func_L00_00722348(arg0) != 0) {
        return 1;
    }
    func_L00_007223F0(arg0);
    if (func_L00_0071B550(arg0, arg1) != 0) {
        return 1;
    }
    if (table[0x30] == 0 || arg0[0x264] != 0 || arg1 != 6) {
        return 0;
    }

    obj = *(u8 **)(arg0 + 0xB8);
    if (*(s32 *)(obj + 4) == 3) {
        text[0] = 0;
    } else {
        char *(*getText)(u8 *) = *(char *(**)(u8 *))(*(u8 **)(obj + 0x58) + 0xF4);

        libc_strncpy(text, getText(obj), sizeof(text));
        text[sizeof(text) - 1] = 0;
        if (*(s32 *)(arg0 + 0x26C) < 0) {
            text[0] = 0;
        }
    }

    {
        u8 *state = mp_menu_manager;
        if (func_L00_00719B80(state, D_00220E70, (u8 *)text, 0, sizeof(text), 0, 0, 0, 1) != 2) {
            if (libc_strlen((u8 *)text) == 0) {
                func_L00_007687A8(table, *(s32 *)(arg0 + 0x26C));
            } else if (*(s32 *)(arg0 + 0x26C) > 0) {
                func_L00_007685D8(table, *(s32 *)(arg0 + 0x26C), (u8 *)text);
            } else {
                func_L00_007683F8(table, (s32)text);
            }
        }
    }
    arg0[0x264] = 1;
    return 1;
}
