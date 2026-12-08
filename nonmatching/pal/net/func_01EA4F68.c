/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 128/340 (49 words differ).
 *
 * Stopped after six stock variants. Best equal-size p1.c scores 128/340 (49 words); p2 has a
 * closer branch shape but is only 328/340. The draft's terminal func_01EA21A0 call becomes a
 * sibling jump, while retail calls it before the shared epilogue. Disabling sibling calls
 * fixes jump form but changes arm alignment and falls short by 12-24 bytes depending on source
 * form. Saved-register ordering and the two distinct callback table cursor calculations also
 * remain. A future result must align the table slot signatures with the providers published by
 * func_01ED2E18.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EA4F68__pal nonmatching/pal/net/func_01EA4F68.c --diff
 */
#include "common.h"

typedef struct Vtbl {
    char pad00[0x18];
    s32 (*unk18)(void *);
    char pad1C[4];
    s32 (*unk20)(void *, s32);
    char pad24[4];
    s32 (*unk28)(void *);
    char pad2C[0x64 - 0x2C];
    void (*unk64)(void *, s32);
} Vtbl;

typedef struct Obj {
    char pad[0x468];
    s32 f468;
} Obj;

extern Vtbl *D_00167F30[];
extern void func_01EA21A0(void *, s32, s32, s32, s32);

void func_01EA4F68__pal(s32 arg0, s32 arg1, s32 arg2, Obj *arg3) {
    s32 mask = arg0 & 0xFFFF;

    if (arg3 != 0) {
        if (arg3->f468 == 2) {
            if (arg2 == 0 && mask != 0xFFFE) {
                func_01EA21A0(arg3, mask, 1, arg1, 0);
                if (D_00167F30[0] != 0 && D_00167F30[0]->unk18(arg3) != 0) goto L505C;
            } else {
                func_01EA21A0(arg3, 0x100, 0, 0, 1);
            }
        } else {
            if (D_00167F30[0] != 0 && D_00167F30[0]->unk18(arg3) != 0) {
                if (arg2 != 0 || mask == 0xFFFE) goto L5078;
L505C:
                D_00167F30[0]->unk20(arg3, mask);
            }
        }
    }
    return;
L5078:
    D_00167F30[0]->unk28(arg3);
    D_00167F30[0]->unk64(arg3, 0xFFFE);
}
