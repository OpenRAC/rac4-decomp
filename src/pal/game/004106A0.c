/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0[4];
} Context;

extern void func_00410468(Context *);
extern s32 func_00410ED0(void *, void *, Context *);
extern s32 func_00411388(Context *, void *, void *);
extern void func_00410478(Context *);

s32 func_004106A0__pal(void *arg0, void *arg1, void *arg2, void *arg3)
{
    Context context;
    s32 result;

    func_00410468(&context);
    result = func_00410ED0(arg0, arg1, &context);
    if (result == 0) {
        result = func_00411388(&context, arg2, arg3);
    }
    func_00410478(&context);
    return result;
}
