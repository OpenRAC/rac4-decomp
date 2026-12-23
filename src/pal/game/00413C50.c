/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0x30];
    void *f30;
    s32 f34;
} Object;

extern void func_00403308(void *, s32, s32);
extern void func_00403440(void *);
extern void func_0040A0D0__pal(Object *);

void func_00413C50__pal(Object *object)
{
    func_00403308(object->f30, 0, object->f34);
    func_00403440(object->f30);
    func_0040A0D0__pal(object);
}
