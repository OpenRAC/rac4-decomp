/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004D5370 (L39); names from relocations vs retail. */
#include "common.h"


extern u8 D_004885B0[];
extern s32 func_00126BE0(s32);
extern s32 func_L00_00511288(s32, s32, s32);

void func_L00_00511170(s32 arg0, s32 arg1)
{
    u8 *p = D_004885B0;
    u8 *q = p + 0x10544;
    u32 i;

    (*(void (**)(void))(p + 0x10720))();
    for (i = 0; i < 0x20; i++) {
        q[i] = 0;
    }
    p = D_004885B0;
    func_00126BE0(*(s32 *)(p + 0x106D4));
    func_L00_00511288(0, arg1 ? -1 : *(s32 *)(p + 0x106B4), arg0);
}
