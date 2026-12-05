/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
} Type1;

typedef struct Type2 {
    s32 f0;
    s32 f4;
    u8 *f8;
} Type2;

extern void *func_0011A370(u8 *, u8 *, s32);
extern s32 func_00536A58(void *arg0, u8 **arg1);
extern s32 func_L00_00534888(void *a, u8 **pp);
extern s32 func_L00_00535150(s32, u8 **);
extern s32 func_L00_005355D0(s32, void *);
extern s32 func_L00_00535948(s32 arg0, s32 arg1);
extern void func_L00_00535E08(u8 **pp, s32 constructed, s32 length, s32 tag, s32 xclass);
extern s32 func_L00_00545EA8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

// Dispatches on the item's tag to the matching writer and returns the length it gives back.
s32 func_L00_00536E60(Type1 *a, u8 **pp)
{
    s32 ret = 0;

    if (a == NULL) return 0;

    switch (a->f0) {
    case 5:
        if (pp != NULL)
            func_L00_00535E08(pp, 0, 0, 5, 0);
        ret = 2;
        break;
    case 2:
    case 0x102:
        ret = func_L00_00535150(a->f4, pp);
        break;
    case 3:
        ret = func_L00_00534888((void *)a->f4, pp);
        break;
    case 4:
        ret = func_00536A58((void *)a->f4, pp);
        break;
    case 6:
        ret = func_L00_005355D0(a->f4, pp);
        break;
    case 0x13:
        ret = func_L00_00545EA8(a->f4, (s32)pp, 0x13, 0);
        break;
    case 0x14:
        ret = func_L00_00545EA8(a->f4, (s32)pp, 0x14, 0);
        break;
    case 0x16:
        ret = func_L00_00545EA8(a->f4, (s32)pp, 0x16, 0);
        break;
    case 0x1B:
        ret = func_L00_00545EA8(a->f4, (s32)pp, 0x1B, 0);
        break;
    case 0x1C:
        ret = func_L00_00545EA8(a->f4, (s32)pp, 0x1C, 0);
        break;
    case 0x1E:
        ret = func_L00_00545EA8(a->f4, (s32)pp, 0x1E, 0);
        break;
    case 0x17:
        ret = func_L00_00535948(a->f4, (s32)pp);
        break;
    case 0x10:
    case 0x11:
        if ((Type2 *)a->f4 == NULL)
            ret = 0;
        else {
            ret = ((Type2 *)a->f4)->f0;
            if (pp != NULL) {
                func_0011A370(*pp, ((Type2 *)a->f4)->f8, ret);
                *pp += ret;
            }
        }
        break;
    }
    return ret;
}
