/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004D5950 (L39); names from relocations vs retail. */
#include "common.h"


extern void func_L00_004F08A0(void *);
extern s32 func_L00_0050CA78(void);

s32 func_L00_00511750(s32 arg) {
    u8 buf[16];
    u8 *p;
    u32 i;
    s32 ok;
    func_L00_004F08A0(buf);
    ok = ((*(u16 *)buf >> 11) & 7) == arg;
    p = buf;
    for (i = 0; i < 2; i++) {
        p[i] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
    }
    return ok;
}
