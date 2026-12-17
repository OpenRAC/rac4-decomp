#include "common.h"

typedef struct S4BCC40_Elem {
    u8 pad0[0x9];
    u8 unk9;
    u8 unkA;
    u8 padB;
} S4BCC40_Elem;

typedef struct S4BCC40_Row {
    S4BCC40_Elem elems[0x40];
    u8 pad300[0x4];
} S4BCC40_Row;

typedef struct S4BCC40_4 {
    u8 pad0[0x4];
    s32 unk4;
    s32 unk8;
    s32 unkC;
} S4BCC40_4;

typedef struct S4BCC40_A1 {
    u8 pad0[0x4];
    s32 unk4;
    S4BCC40_4 *unk8;
} S4BCC40_A1;

typedef struct S4BCC40_A0 {
    u8 pad0[0x54];
    s32 unk54;
} S4BCC40_A0;

extern s32 D_0021F930;
extern S4BCC40_Row D_001F87F0[];

extern s32 func_004A1A60(s32 *, s32);
extern s32 func_0045E038(s32);
extern s32 func_00505238(s32, s32);
extern void func_00504F68(s32, s32);
extern s32 func_0054AB78(s32);
extern s32 func_0054AB08(s32, s32);
extern S4BCC40_4 *func_0054A998(s32);
extern s32 func_00505328(s32, u32);
extern void func_004BCE98(S4BCC40_A1 *, s32, s32);

void func_004BCC40(S4BCC40_A0 *arg0, S4BCC40_A1 *arg1, s32 arg2) {
    s32 s2 = 0;
    s32 fp = 0;
    S4BCC40_4 *s4 = arg1->unk8;

    if (s4->unk8 == 1) {
        func_00505238(func_004A1A60(&arg1->unk4, 9), func_0045E038(s4->unkC));
        func_00504F68(func_004A1A60(&arg1->unk4, 9), 1);
        func_00504F68(func_004A1A60(&arg1->unk4, 3), 0);
        func_00504F68(func_004A1A60(&arg1->unk4, 2), 0);
    } else {
        s32 idx;
        S4BCC40_4 *tmp;
        S4BCC40_Elem *elem;

        idx = func_0054AB78(D_0021F930);
        tmp = func_0054A998(func_0054AB08(idx, s4->unk4));
        func_00505238(func_004A1A60(&arg1->unk4, 3), func_0045E038(tmp->unk8));
        elem = (S4BCC40_Elem *)((u8 *)D_001F87F0 + (s4->unk4 * 0xC + ((idx - 1) % 20) * 0x304));
        s2 = elem->unk9 != 0;
        if (s2 != 0) {
            fp = elem->unkA;
        }
    }

    if (arg2 == arg0->unk54) {
        func_00505328(func_004A1A60(&arg1->unk4, 3), 0x80D0D0D0);
    } else {
        func_00505328(func_004A1A60(&arg1->unk4, 3), 0x80808080);
    }
    func_004BCE98(arg1, s2, fp);
}
