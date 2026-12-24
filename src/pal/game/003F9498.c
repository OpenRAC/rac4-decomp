/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0x10];
    char f10[0x10];
} Context;

extern void func_003F86B0__pal(void *, Context *, void *, u32);
extern void func_003F8670(void *, Context *, void *, void *, u32);

s32 func_003F9498__pal(Context *context, u32 length, void *input, void *output)
{
    if (input == output) {
        func_003F86B0__pal(output, context, context->f10, length >> 4);
    } else {
        func_003F8670(input, context, output, context->f10, length >> 4);
    }
    return 0;
}
