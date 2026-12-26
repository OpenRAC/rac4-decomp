#include "common.h"
#include "names/core.h"
#include "names/levels.h"

s32 libc_memset(void *, s32, s32);
void func_0077CFA0(s32, void *);

// Reset the object's flags and bytes (+0, +0x60, +0x2F4C..+0x2F89), set the
// three words at +0x2F8C..+0x2F94 to -1, run func_0077CFA0 for +0x2F9C and
// clear the 0x2EE0 bytes at +0x2FBC.
void mp_news_reset(u8 *object) {
    s32 minusOne = -1;
    object[0] = 0;
    object[0x60] = 0;
    object[0x2F4C] = 0;
    object[0x2F54] = 0;
    object[0x2F5D] = 0;
    object[0x2F5C] = 0;
    object[0x2F89] = 0;
    *(s32 *)(object + 0x2F8C) = minusOne;
    *(s32 *)(object + 0x2F90) = minusOne;
    *(s32 *)(object + 0x2F94) = minusOne;
    func_0077CFA0(*(s32 *)(object + 0x2FB4), object + 0x2F9C);
    libc_memset(object + 0x2FBC, 0, 0x2EE0);
}
