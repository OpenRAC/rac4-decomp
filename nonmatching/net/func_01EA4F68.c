/* Not matching yet: BYTES 128/340 (tools/try_func.py func_01EA4F68 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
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

extern Vtbl *D_00167F30;
extern void func_01EA21A0(void *, s32, s32, s32, s32);

void func_01EA4F68(s32 arg0, s32 arg1, s32 arg2, Obj *arg3) {
    s32 mask = arg0 & 0xFFFF;

    if (arg3 != 0) {
        if (arg3->f468 == 2) {
            if (arg2 == 0 && mask != 0xFFFE) {
                func_01EA21A0(arg3, mask, 1, arg1, 0);
                if (D_00167F30 != 0 && D_00167F30->unk18(arg3) != 0) goto L505C;
            } else {
                func_01EA21A0(arg3, 0x100, 0, 0, 1);
            }
        } else {
            if (D_00167F30 != 0 && D_00167F30->unk18(arg3) != 0) {
                if (arg2 != 0 || mask == 0xFFFE) goto L5078;
L505C:
                D_00167F30->unk20(arg3, mask);
            }
        }
    }
    return;
L5078:
    D_00167F30->unk28(arg3);
    D_00167F30->unk64(arg3, 0xFFFE);
}
