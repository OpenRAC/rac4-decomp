/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_record_validation.h"
extern s32 func_003FD630(Node *node);

extern s32 func_004079D0(Node *, void *, s32 *, s32, Node *, s32);

s32 func_003FF440(Node *object, void *output, s32 *written, s32 capacity, Node *argument, s32 mode)
{
    s32 result = func_003FD5F8(object);

    if (result != 0) {
        return result;
    }
    result = func_003FD630(argument);
    if (result != 0) {
        return result;
    }
    return func_004079D0(object, output, written, capacity, argument, mode);
}
