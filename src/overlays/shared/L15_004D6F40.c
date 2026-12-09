#include "common.h"

extern s32 func_L15_004D6800(s32 *arg0, s32 arg1, ...);
extern s32 func_L00_005C9638(s16 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);
extern s32 D_0021DDB8;

/* Re-arms the 0x250 counter from a global and calls a 4-int/4-float routine when the entry at 0x24C loads. */
void func_L15_004D6F40(void *arg0) {
    void *p;
    s32 r;

    p = *(void **)((u8 *)arg0 + 0xAC);
    if (*(s32 *)((u8 *)p + 0x250) <= 0) {
        r = func_L15_004D6800((s32 *)((u8 *)p + 0x24C), 2, 0x2B0C, 0x2B0D);
        *(s32 *)((u8 *)p + 0x218) = r;
        if (r >= 0) {
            *(s32 *)((u8 *)p + 0x250) = D_0021DDB8;
            *(s32 *)((u8 *)p + 0x21C) = D_0021DDB8;
            func_L00_005C9638(*(s16 *)((u8 *)p + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
        }
    }
}
