#include "common.h"
#include "names/level_00.h"

typedef struct {
    f32 value;
    s32 count;
} Counter;

extern void *func_00476690(void *object);
extern s32 is_multiplayer;
extern s32 D_0021E6B8;
extern f32 D_00220340;

/* Rescale the count and update its floating-point copy. */
void func_L00_00693238(void *object)
{
    if (is_multiplayer == 0 && D_0021E6B8 == 1) {
        Counter *obj = func_00476690(object);

        if (obj != NULL) {
            s16 count = (s32)(obj->count * D_00220340);
            obj->count = count;
            obj->value = count;
        }
    }
}
