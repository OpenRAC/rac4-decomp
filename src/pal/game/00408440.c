/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[8];
    s32 (*f8)();
} Methods;

extern s32 func_004094E0();

s32 func_00408440(Methods *methods)
{
    methods->f8 = func_004094E0;
    return 0;
}
