#include "common.h"
#include "names/core.h"

extern s32 libc_strlen(u8 *);
extern void func_L00_007162A0(void *);

/* stores arg1 at +0xB78, measures it (or the buffer at +0xB7C when null) into +0xF7C, then calls func_L00_007162A0 */
void func_L00_007158E8(u8 *arg0, u8 *arg1) {
    *(u8 **)(arg0 + 0xB78) = arg1;
    if (arg1 != 0) {
        *(s32 *)(arg0 + 0xF7C) = libc_strlen(arg1);
    } else {
        *(s32 *)(arg0 + 0xF7C) = libc_strlen(arg0 + 0xB7C);
    }
    func_L00_007162A0(arg0);
}
