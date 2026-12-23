/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0xC];
    char *fC;
    char f10[0x2C];
    char f3C[0x28];
    s32 f64;
    s32 f68;
    char _p6C[0xC];
} Object;

extern char D_003CCF48[];
extern void *func_004033B0(s32);
extern void func_00403308(void *, s32, s32);
extern void func_004076C8__pal(Object *, s32);
extern void func_00407360(void *, s32, s32, s32);
extern void func_00407110(void *, s32, s32, s32);

Object *func_004066E8__pal(Object *object, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    if (object == NULL) {
        object = func_004033B0(0x78);
        if (object == NULL) {
            return NULL;
        }
    }
    func_00403308(object, 0, 0x78);
    func_004076C8__pal(object, arg1);
    object->fC = D_003CCF48;
    object->f64 = arg6;
    object->f68 = arg7;
    func_00407360(object->f10, arg1, arg4, arg5);
    func_00407110(object->f3C, arg1, arg2, arg3);
    return object;
}
