#include "common.h"

extern void func_0045CA60(s32, s32, s32);
extern s32 func_0047F568(s32, s32, s32, s32, u8 *);
extern s32 func_004800B0(s32, s32);
extern void func_004E5550(void);

typedef struct {
    s32 mode;
    u8 pad[0x4B];
    u8 active;
    s32 field50;
    s32 dispatchMode;
    s32 argument;
} State;

extern State D_003D9C48;

void func_004D4530(void) {
    switch (D_003D9C48.dispatchMode) {
    case 5:
        func_004E5550();
        func_004800B0(0, 0);
        break;
    case 3:
        func_0047F568(4, 1, 10, 0, NULL);
        break;
    case 1:
        func_0045CA60(D_003D9C48.argument, 0, -1);
        func_004800B0(0, 0);
        break;
    case 6:
        func_004800B0(0, 0);
        break;
    case 0:
    case 2:
    case 4:
        break;
    }
}
