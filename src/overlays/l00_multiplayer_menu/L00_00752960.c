#include "common.h"

typedef struct {
    u8 b4;
    u8 b5;
    u8 pad2[2];
    s32 val;
} Opt;

typedef struct {
    s32 pad0;
    Opt opts[7];
    u8 pad3C[4];
    u8 mask;
    u8 pad41[0x1E0 - 0x41];
} Rec;

extern s32 D_00171948[];
extern Rec D_003DB030[];
extern u32 D_004EC530[];
extern s32 D_004EC560[];
extern u8 *D_00220D14;
extern u8 *D_0021DDCC;
s32 D_002213B8 = 0;
s32 D_002213BC = 0;
s32 D_002213D4 = 0;
extern void func_00464AF8(s32);
extern s32 func_L00_0071B550();
extern s32 func_L00_00752D80(void *);
extern s32 func_L00_00752E40(void *);
extern s32 func_L00_00752EC8(void *);
extern void func_L00_00753228(void *);
extern s32 func_L00_00753930(void *);
extern void func_L00_00753A18(void *);


s32 func_L00_00752960(u8 *arg0, s32 *arg1) {
    s32 *ids;
    u32 *masks;
    s32 *vals;
    Rec *rec;
    s32 i;
    s32 j;
    s32 r;
    s32 k;

    if ((D_002213BC != 0 && D_00171948[2] == 2 && D_00171948[5] != 0)
        || (D_00171948[2] == 2 && D_00171948[4] != 0)) {
        if (((s32 (*)(u8 *))(*(void **)(*(u8 **)((u8 *)*(u8 **)(D_00220D14 + 0x108) + 0x58) + 0x144)))(*(u8 **)(D_00220D14 + 0x108)) == 0x1E) {
            D_002213BC = 0;
            D_002213D4 = 7;
            return 1;
        }
        D_00171948[4] = 0;
        func_00464AF8(0xB);
    }
    if (D_002213B8 != -1 && (*(s32 *)(D_0021DDCC + 0x1A0) & 1)) {
        func_L00_00753A18(arg0);
        func_L00_00753228(arg0);
        return 1;
    }
    ids = (s32 *)(arg0 + 0x26C);
    for (j = 0; j < 5; j++) {
        if (ids[j] != -2) {
            ids[j] = 0;
        }
    }
    if (D_002213B8 != -1) {
        for (i = 0; i < 5; i++) {
            if (D_003DB030[D_002213B8].mask & D_004EC530[i]) {
                ids[i] = -2;
                ((void (*)(u8 *, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xD8)) + 0x58) + 0xD0)))((*(u8 **)(arg0 + 0xD8)), D_004EC560[i]);
            }
        }
    }
    if (((s32 (*)(u8 *))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xB4)) + 0x58) + 0xC0)))((*(u8 **)(arg0 + 0xB4)))) {
        rec = &D_003DB030[D_002213B8];
        k = ((s32 (*)(u8 *))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xB4)) + 0x58) + 0xA8)))((*(u8 **)(arg0 + 0xB4)));
        ((void (*)(u8 *, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xB8)) + 0x58) + 0xA4)))((*(u8 **)(arg0 + 0xB8)), rec->opts[k].b5);
        ((void (*)(u8 *, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xBC)) + 0x58) + 0xA4)))((*(u8 **)(arg0 + 0xBC)), rec->opts[k].b4);
        ((void (*)(u8 *, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xC0)) + 0x58) + 0xD4)))((*(u8 **)(arg0 + 0xC0)), rec->opts[k].val);
    }
    func_L00_00753228(arg0);
    switch (*arg1) {
    case 7:
        r = func_L00_00752D80(arg0);
        goto check;
    case 6:
        if (*(s32 *)((*(u8 **)(arg0 + 0xE8)) + 4) == 3) {
            break;
        }
        r = func_L00_00752EC8(arg0);
        goto check;
    case 5:
        r = func_L00_00752E40(arg0);
    check:
        if (r != 0) {
            return 1;
        }
        break;
    case 3:
    case 4:
        if (*(s32 *)(arg0 + 0x230) != 6) {
            break;
        }
        ((void (*)(u8 *, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xC8)) + 0x58) + 0x18)))((*(u8 **)(arg0 + 0xC8)), *arg1);
        if (((s32 (*)(u8 *))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xC8)) + 0x58) + 0x78)))((*(u8 **)(arg0 + 0xC8)))) {
            func_L00_00753930(arg0);
        }
        return 1;
    }
    return func_L00_0071B550(arg0, *arg1) != 0;
}
