/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0x10];
    char f10[0x2C];
    char f3C[0x34];
    void *f70;
    s32 f74;
} Object;

extern void func_004073F0(void *);
extern void func_00407198(void *);
extern void func_00403308(void *, s32, s32);
extern void func_00403440(void *);

void func_004067D8__pal(Object *object)
{
    func_004073F0(object->f10);
    func_00407198(object->f3C);
    if (object->f70 != NULL) {
        func_00403308(object->f70, 0, object->f74 * 2);
        func_00403440(object->f70);
    }
}
