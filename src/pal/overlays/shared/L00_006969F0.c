#include "common.h"
#include "names/pal/level_00.h"

typedef struct {
    f32 value;
    s32 count;
} Counter;

extern void *func_00476690(void *object);
extern s32 is_multiplayer;
extern s32 D_0021EE58;
extern f32 D_L00_002203F8;

/* Rescale the count and update its floating-point copy. */
void func_L00_006969F0(void *object)
{
    if (is_multiplayer == 0 && D_0021EE58 == 1) {
        Counter *obj = func_00476690(object);

        if (obj != NULL) {
            s16 count = (s32)(obj->count * D_L00_002203F8);
            obj->count = count;
            obj->value = count;
        }
    }
}
