#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 func_0045E850(s32);
extern void func_L00_0071D890(s32, s32, void *, s32, s32, s32, s32, f32);
extern void mp_game_join_with_dialogs(s32, s32, s32, s32);
extern s32 func_0011D9A8(void *, void *, void *, void *);
extern s32 libc_snprintf(void *, s32, s32, void *);
extern u8 D_003F3E78[];
extern u8 D_00220B18[];
s32 D_00220AF4 = 0;
s32 D_00220AF8 = 0;
s32 D_00220B04 = 0;
s32 D_00220B08 = 0;
u8 D_00220B0D = 0;
u8 D_00220B0E = 0;
u8 D_00220B0F = 0;
s32 mp_menu_manager = 0;

void func_L00_0070ECB0(void) {
    u8 work[0x40];
    u8 buf[0x100];
    s32 id;
    s32 obj = mp_menu_manager;

    if (D_00220B0D != 0) {
        D_00220B0D = 0;
        func_L00_0071D890(obj, func_0045E850(0x33E9), D_003F3E78, 4, 0, 0, 0, 0.6f);
        mp_game_join_with_dialogs(D_00220B08, D_00220B04, 0, 0);
    } else if (D_00220B0E != 0) {
        D_00220B0E = 0;
        D_00220AF4 = -1;
        D_00220AF8 = -1;
        func_L00_0071D890(obj, func_0045E850(0x33ED), D_003F3E78, 4, 0, 0, 0, 0.6f);
    } else {
        D_00220B0F = 0;
        D_00220AF4 = -1;
        D_00220AF8 = -1;
        func_0011D9A8(D_003F3E78, D_00220B18, &id, work);
        libc_snprintf(buf, 0x100, func_0045E850(id), work);
        func_L00_0071D890(obj, func_0045E850(0x33EE), buf, 4, 0, 0, 0, 0.6f);
    }
}
