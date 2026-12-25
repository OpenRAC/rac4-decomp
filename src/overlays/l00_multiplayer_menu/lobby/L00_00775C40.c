#include "common.h"

extern s32 func_0011D9A8(void *, const char *, ...);
extern u8 D_004C1808[];
/* Read callback for the two index files: keeps the one with the newer sequence number at +0x98.
   With no more files it moves the command to state 1 if none was found, else 3. */
void func_L00_00775C40(s32 unused0, u8 *file, s32 unused2, u8 *command) {
    u32 a;
    u32 slot;
    s32 v;
    (void)unused0;
    (void)unused2;
    if (file != 0) {
        if ((func_0011D9A8(file, (const char *)D_004C1808, &a, &slot) ^ 2) == 0 && slot < 2 &&
            (*((u8 *)command + 0x10) == 0 || *(u32 *)(file + 0x98) > *(u32 *)(command + 0x30))) {
            *(u32 *)(command + 0x14) = slot;
            *((u8 *)command + 0x10) = 1;
            *(u32 *)(command + 0x30) = *(u32 *)(file + 0x98);
        }
    } else {
        if (*(s32 *)(command + 0x14) == -1) {
            *(s32 *)(command + 0x1C) = 1;
        } else {
            *(s32 *)(command + 0x1C) = 3;
        }
    }
}
