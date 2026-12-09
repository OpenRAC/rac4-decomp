/* cflags: @ee296 -Os -G0 @eeas */
#include "common.h"

typedef struct Type1 Type1;
typedef void (*Type2)(Type1 *, s32, u32, u32, s32, s32, s32, s32,
                      f32, f32, f32, f32, f32);
typedef struct {
    u8 pad00[0x44];
    Type2 f44;
} Type3;

struct Type1 {
    Type3 *f0;
};

/* Calls the object's method at 0x44 with mode 1, zeros and depth 100000, dropping the third float. */
void func_01EECCF4(Type1 *arg0, s32 arg1, u32 arg2, u32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8)
{
    arg0->f0->f44(arg0, arg1, arg2, arg3, 1, 0, 0, 0, arg4, arg5, arg7, arg8, 100000.0f);
}
