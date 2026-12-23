/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0xC];
    char *fC;
    char _p10[0x20];
    char f30[8];
} Object;

extern char D_003CD448[];
extern s32 func_0040A030__pal(Object *, s32, s32, s32);
extern void func_00403308(void *, s32, s32);

void func_00413C08__pal(Object *object, s32 arg1, s32 arg2)
{
    func_0040A030__pal(object, arg1, arg2, 0);
    func_00403308(object->f30, 0, 8);
    object->fC = D_003CD448;
}
