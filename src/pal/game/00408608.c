/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_00403330(void *, void *, s32);
extern void func_00408598__pal(void *);
extern s32 func_00403380(void *, void *, s32);
extern void func_00403308(void *, s32, s32);

s32 func_00408608__pal(void *key)
{
    char copy[8];
    s32 result;

    func_00403330(copy, key, 8);
    func_00408598__pal(copy);
    result = func_00403380(copy, key, 8) != 0 ? 0x21E : 0;
    func_00403308(copy, 0, 8);
    return result;
}
