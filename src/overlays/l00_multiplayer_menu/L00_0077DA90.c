/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
typedef struct Obj {
    u8 *vtbl;
} Obj;

typedef void (*BoxFn)(Obj *, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
typedef void (*DrawFn)(Obj *, s32, f32, f32, s32, s32, s32, s32, s32, s32);

void func_L00_0077DA90(Obj *self, s32 a1, s32 a2, s32 a3, f32 x, f32 y, f32 unused, f32 w, f32 h, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9) STACK_ARGS;

/* Draw a box centred vertically on y, then the object on top of it. */
void func_L00_0077DA90(Obj *self, s32 a1, s32 a2, s32 a3, f32 x, f32 y, f32 unused, f32 w, f32 h, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9)
{
    (*(BoxFn *)(self->vtbl + 0x44))(self, a1, a2, a3, x, y - h * 0.5f, w, h, 0.0f, 2, 0, 0, a9);
    (*(DrawFn *)(self->vtbl + 0x10))(self, a1, x, y, a4, a6, a7, a8, 0, a9);
}
