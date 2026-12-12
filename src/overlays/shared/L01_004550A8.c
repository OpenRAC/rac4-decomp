#include "common.h"

typedef struct {
    u8 pad[0x18];
    s32 t[1][4];
} Type1;

extern s32 D_1711D0[];
extern Type1 D_171D38[];
extern s32 D_171E00[][10];

/* On state 2, when arg5's 0x6C is clear, clear its slot in the D_171E00 and D_171D38 tables. */
void func_L01_004550A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 *arg5) {
    if (arg1 == 2 && *(s32 *)(arg5 + 0x6C) == 0) {
        D_171E00[D_1711D0[*(s32 *)(*(u8 **)(arg5 + 0x48) + 0x2F10)]][arg5[0x3C]] = 0;
        D_171D38[0].t[D_1711D0[*(s32 *)(*(u8 **)(arg5 + 0x48) + 0x2F10)]][arg5[0x3C]] = 0;
    }
}
