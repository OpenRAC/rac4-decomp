#include "common.h"
#include "pal/l01_callback_head.h"
#include "pal/object_callback.h"
#include "names/game.h"
#include "names/level_01.h"
extern struct PalObjectCallbackNode *draw_callbacks;

typedef int Quadword __attribute__((mode(TI)));

extern void func_L01_0048C2C0(void *, Quadword, s32, s32, s32, s32, s32, s32, f32, f32);
extern void func_L01_0048C618(void *);

/* Initialize the object and register its update callback. */
void func_L01_0048C5B0(void *object)
{
    PalObjectCallback callback;

    func_L01_0048C2C0(object, 0, 30, 7, 5, 5, 255, 0, 1.0f, -5.0f);
    callback = func_L01_0048C618;
    callback_list_append(&draw_callbacks, callback, object);
}
