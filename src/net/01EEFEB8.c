/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct { char _p0[0x7F0]; s32 f7F0; } Type1;
extern void *func_01EF04A4(s32, s32, s32, s32, void *);
extern void func_01F0C090(void *, s32);
extern void *func_0011A518(void *, s32, u32);
extern Type1 *D_0016E440;
extern char D_0019C500[];

Type1 *func_01EEFEB8(s32 a0)
{
    if (D_0016E440 == NULL) {
        D_0016E440 = (Type1 *)func_01EF04A4(a0, 0x7F4, 0, 0x18, D_0019C500);
        if (D_0016E440 == NULL) {
            func_01F0C090(D_0019C500, 0x19);
        }
        func_0011A518(D_0016E440, 0, 0x7F0);
        D_0016E440->f7F0 = a0;
    }
    return D_0016E440;
}
