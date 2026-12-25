#include "common.h"
extern s8 D_0022323C;
/* Sets a global flag when the byte at offset 0x30 of the object is nonzero. */
void func_L00_0070CE98(void *object) {
    if ((*(u8 *)((u8 *)(object) + 0x30)) != 0) {
        D_0022323C = 1;
    }
}
