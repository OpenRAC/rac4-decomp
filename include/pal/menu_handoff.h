#ifndef PAL_MENU_HANDOFF_H
#define PAL_MENU_HANDOFF_H

#include "common.h"

typedef struct PalMenuHandoffChild PalMenuHandoffChild;

typedef struct {
    u8 pad[0x140];
    void (*refresh)(PalMenuHandoffChild *);
} PalMenuHandoffMethods;

struct PalMenuHandoffChild {
    u8 pad00[0x58];
    PalMenuHandoffMethods *methods;
    u8 pad5C[0x4C];
    u8 fA8;
    u8 fA9;
    u8 padAA[0x18E];
    u32 f238;
    u8 pad23C[4];
    u32 f240;
    u8 pad244[0xC];
    s32 f250;
    s32 f254;
    u8 pad258[0xC];
    u8 f264;
};

extern u8 D_00220AD0;
extern u8 D_00220AD1;

typedef struct {
    u8 pad00[0x2D];
    u8 f2D;
    u8 pad2E[0x40 - 0x2E];
    u8 f40;
    u8 pad41[0xDC - 0x41];
    u8 fDC;
    u8 padDD[0x1E0 - 0xDD];
} PalMenuHandoffRecord;

extern PalMenuHandoffRecord D_003DB030[];
extern s32 D_L00_0021DF08;
void func_L00_007568E8(void);
s32 func_0047FEB0(s32, s32, s32, s32, u8 *);

#endif
