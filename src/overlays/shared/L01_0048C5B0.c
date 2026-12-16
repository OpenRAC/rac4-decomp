#include "common.h"
#include "pal/l01_callback_head.h"
#include "pal/object_callback.h"
extern struct PalObjectCallbackNode *D_00222A9C;

typedef int Quadword __attribute__((mode(TI)));

extern void func_L01_0048C2C0(void *, Quadword, s32, s32, s32, s32, s32, s32, f32, f32);
extern void func_L01_0048C618(void *);

/* Initialize the object and register its update callback. */
void func_L01_0048C5B0(void *object)
{
    PalObjectCallback callback;

    func_L01_0048C2C0(object, 0, 30, 7, 5, 5, 255, 0, 1.0f, -5.0f);
    callback = func_L01_0048C618;
    func_004493E8(&D_00222A9C, callback, object);
}
