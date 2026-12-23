/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Context Context;
typedef struct { s32 h; s32 cur; void (*cb)(s32); } Buffer;

typedef struct {
    s32 (*f0)(s32 *, s32, s32, Context *, s32, s32);
    s32 (*f4)(s32, s32, s32, s32, Context *, s32, s32);
    char _p8[0xC];
    char _p14[4];
    s32 (*f18)(Buffer *);
} Operations;

struct Context { char _p0[0xC]; Operations *fC; };
typedef struct { char _p0[8]; s32 f8; char _pC[4]; Buffer f10; } Object;
extern s32 func_00403280(Buffer *, s32);
extern s32 func_00408260__pal(s32);

s32 func_004075B8__pal(Object *object, s32 arg1, s32 arg2, Context *context, s32 arg4, s32 arg5)
{
    s32 size;
    s32 result;

    result = context->fC->f0(&size, arg1, object->f8, context, arg4, arg5);
    if (result != 0) {
        return func_00408260__pal(result);
    }
    result = func_00403280(&object->f10, size);
    if (result != 0) {
        return result;
    }
    if (context->fC->f18 != NULL) {
        result = context->fC->f18(&object->f10);
        if (result != 0) {
            return func_00408260__pal(result);
        }
    }
    result = context->fC->f4(object->f10.h, arg1, object->f8, arg2, context, arg4, arg5);
    if (result != 0) {
        return func_00408260__pal(result);
    }
    return 0;
}
