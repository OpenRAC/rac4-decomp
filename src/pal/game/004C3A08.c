#include "common.h"

typedef struct {
    u8 pad0[0x8];
    s32 flags;
    s32 selection;
    u8 pad10[0x74 - 0x10];
} State;

typedef struct {
    s32 f0;
    s32 f4;
} Type1;

typedef struct {
    s32 first, second, third;
} Resource;

typedef struct {
    u8 pad0[0x14];
    u16 f14;
} Type2;

extern State D_0030B7F8[];
extern Type1 D_003D2308[];
extern Resource D_003D21F0[];
extern s32 D_00221980;
extern s32 D_00221988;

extern s32 func_00505B20(void);
extern void *func_00510BE8(s32 arg0);
extern s32 func_004978C0(s32 i);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern u32 func_004C3820(s32 choice);
extern s32 func_00505328(s32 handle, u32 value);
extern u8 func_0054A7E0(s32 base, s32 i);
extern s32 func_004989F0(s32 kind);
extern s32 func_00504F68(u32 id, s32 enabled);
extern void *func_00549B00(s32 arg0);
extern s32 func_005054F8(u32 id, s32 amount);

/* Refreshes the 9 menu entries, shows or hides the entries of the owner's selected item, then clears bit 0x40 of the owner state flags. */
void func_004C3A08__pal(void) {
    s32 owner = func_00505B20();
    State *state = &D_0030B7F8[owner];
    u8 *hero = func_00510BE8(owner);
    s32 slot = func_004978C0(state->selection);
    s32 item;
    s32 i;

    for (i = 0; i < 9; i++) {
        func_00505328(func_004A1A60(&D_00221988, D_003D2308[i].f0), func_004C3820(i));
    }
    item = func_0054A7E0(*(s32 *)(hero + 0x26E4), slot);
    if (item != 0) {
        s32 kind = func_004989F0(item);

        func_00504F68(func_004A1A60(&D_00221980, D_003D21F0[state->selection].third), 1);
        func_00505328(func_004A1A60(&D_00221980, D_003D21F0[state->selection].third), kind);
        func_00504F68(func_004A1A60(&D_00221980, 0x58), 1);
        func_005054F8(func_004A1A60(&D_00221980, 0x58), ((Type2 *)func_00549B00(item))->f14);
        func_00505328(func_004A1A60(&D_00221980, 0x58), kind);
    } else {
        func_00504F68(func_004A1A60(&D_00221980, D_003D21F0[state->selection].third), 0);
        func_00504F68(func_004A1A60(&D_00221980, 0x58), 0);
    }
    state->flags &= ~0x40;
}
