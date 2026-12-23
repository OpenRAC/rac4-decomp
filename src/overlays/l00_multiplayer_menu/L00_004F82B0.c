/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern void (*D_004668D8)(void);
void func_L00_004F84C8(s32, s32, s32, s32, s32);

void func_L00_004F82B0(void) {
    if (D_004668D8 == NULL) {
        func_L00_004F84C8(0x1A, 0x88, 0xE, 0, 0);
        return;
    }
    D_004668D8();
}
