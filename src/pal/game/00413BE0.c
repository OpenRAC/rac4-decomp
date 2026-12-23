/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Object Object;

typedef struct {
    void (*f0)(Object *object);
} Methods;

struct Object {
    char _p0[0xC];
    Methods *fC;
};

void func_00413BE0__pal(Object *object)
{
    object->fC->f0(object);
}
