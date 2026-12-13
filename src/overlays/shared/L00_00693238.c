#include "common.h"

typedef struct {
    f32 value;
    s32 count;
} Counter;

extern void *func_00476690(void *object);
extern s32 D_0021E6B4;
extern s32 D_0021E6B8;
extern f32 D_00220340;

/* Rescale the count and update its floating-point copy. */
void func_L00_00693238(void *object)
{
    if (D_0021E6B4 == 0 && D_0021E6B8 == 1) {
        Counter *obj = func_00476690(object);

        if (obj != NULL) {
            s16 count = (s32)(obj->count * D_00220340);
            obj->count = count;
            obj->value = count;
        }
    }
}
