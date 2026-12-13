/* cflags: -O2 -G8 -Wa,-G0 -Wuninitialized */
#include "common.h"
extern s32 func_00505B20(void);
extern s32 func_00497810(u32);
extern s32 func_00501638(void *, s32, s32);
extern s32 func_00505B70(s32, s32);
extern s32 func_004A1A60(void *, s32);
extern u32 func_004989C0(s32, s32);
extern s32 func_00505328(s32, u32);
extern s32 func_004A09E8(s32);
extern s32 func_00504238(s32, f32, f32);
extern s32 func_005058E0(s32, f32, f32);
extern s32 func_00505040(u32, s32);
extern s32 func_00504E68(s32, u32, s32);
extern s32 func_00505410(u32, f32);
extern s32 func_00505DD0(s32, s32);
extern s32 D_002216B0;
typedef struct {
    u8 bytes_00[0x18];
    s32 value[4][4];
    s32 word_58;
    u8 bytes_5c[8];
} D_003092A0_t;
extern D_003092A0_t D_003092A0[];
/* Configures two entries for the selected player and attaches the second. */
s32 func_004AF508(void) {
    s32 player = func_00505B20();
    s32 item;
    s32 parent;
    switch (func_00497810(func_00505B20())) {
    case 0: case 2:
        func_00501638(&D_002216B0, 13, -1);
        D_003092A0[player].word_58 = 2;
        break;
    case 1: case 3: case 4:
        func_00501638(&D_002216B0, 14, -1);
        D_003092A0[player].word_58 = 0;
        break;
    }
    func_00505B70(6, D_002216B0);
    item = func_004A1A60(&D_002216B0, 6);
    func_00505328(item, func_004989C0(player, 1));
    func_004A09E8(func_004A1A60(&D_002216B0, 100));
    func_00504238(func_004A1A60(&D_002216B0, 100), 0.128f, 0.74f);
    func_005058E0(func_004A1A60(&D_002216B0, 100), 1.0f, 1.0f);
    func_00505328(func_004A1A60(&D_002216B0, 100), 0x80D0D0D0u);
    func_00505040(func_004A1A60(&D_002216B0, 100), 1);
    func_00504E68(func_004A1A60(&D_002216B0, 100), 3, 2);
    func_00505410(func_004A1A60(&D_002216B0, 100), 0.0f);
    parent = D_002216B0;
    return func_00505DD0(parent, func_004A1A60(&D_002216B0, 100));
}
