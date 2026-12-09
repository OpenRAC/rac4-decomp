/* cflags: -mno-split-addresses */
#include "common.h"

extern void *func_00578270(void *);
extern u8 *D_222B14[];
extern u32 D_222B30;

// Set the caller flag, then update configs for mobys outside class 0x268B.
void func_L05_004AC0B0(u8 *arg0) {
    u8 *cur;
    void *cfg;

    arg0[0x30] = 0xFF;
    cur = D_222B14[0];
    while (cur < (u8 *)D_222B30) {
        if ((*(s16 *)(cur + 0xBC)) != 0x268B) {
            cfg = func_00578270(cur);
            if (cfg != NULL) {
                *(f32 *)((u8 *)cfg + 0x38) = 48.0f;
                *(f32 *)((u8 *)cfg + 0x34) = 48.0f;
                *(s16 *)(cur + 0x32) = 0x80;
            }
        }
        cur += 0x100;
    }
}
