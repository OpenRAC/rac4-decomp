/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0x40];
    char *f40;
} Object;

extern char D_003CD3B0[];
extern char D_003CD3B8[];
extern void *func_004033B0(s32);
extern void func_00413C08__pal(Object *, s32, char *);

Object *func_0040A3F8__pal(Object *object, s32 arg1)
{
    if (object == NULL) {
        object = func_004033B0(0x44);
        if (object == NULL) {
            return NULL;
        }
    }
    func_00413C08__pal(object, arg1, D_003CD3B8);
    object->f40 = D_003CD3B0;
    return object;
}
