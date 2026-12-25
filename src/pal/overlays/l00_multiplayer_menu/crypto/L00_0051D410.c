/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

extern const char D_004AE1F8[];
extern s32 func_L00_004FAFF0(u8 *field, s32 increment, s32 category, const char *file, s32 line);

void func_L00_0051D410__pal(u8 *object)
{
    func_L00_004FAFF0(object + 8, 1, 0xA, D_004AE1F8, 0xAE);
}

void func_L00_00508378(u8 *object)
{
    func_L00_0051D410__pal(object);
}
