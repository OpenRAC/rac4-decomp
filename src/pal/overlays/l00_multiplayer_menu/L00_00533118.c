/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_record_validation.h"

extern s32 func_L00_00543B88(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00543C40(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00543CF8(Node *, void *, s32 *, s32, Node *, s32);
extern s32 func_L00_00543D90(Node *, void *, s32 *, s32, Node *, s32);

s32 func_L00_00532E10(Node *object, void *output, s32 *written, s32 capacity, const void *input, s32 length, Node *argument, s32 mode)
{
    s32 result = func_003FD5F8(object);

    if (result != 0) {
        return result;
    }
    result = func_L00_00531310(argument);
    if (result != 0) {
        return result;
    }
    return func_L00_00543B88(object, output, written, capacity, input, length, argument, mode);
}

s32 func_L00_00533038(Node *object, void *output, s32 *written, s32 capacity, const void *input, s32 length, Node *argument, s32 mode)
{
    s32 result = func_003FD5F8(object);

    if (result != 0) {
        return result;
    }
    result = func_L00_00531310(argument);
    if (result != 0) {
        return result;
    }
    return func_L00_00543C40(object, output, written, capacity, input, length, argument, mode);
}

s32 func_L00_00532EF0(Node *object, void *output, s32 *written, s32 capacity, Node *argument, s32 mode)
{
    s32 result = func_003FD5F8(object);

    if (result != 0) {
        return result;
    }
    result = func_L00_00531310(argument);
    if (result != 0) {
        return result;
    }
    return func_L00_00543CF8(object, output, written, capacity, argument, mode);
}

s32 func_L00_00533118(Node *object, void *output, s32 *written, s32 capacity, Node *argument, s32 mode)
{
    s32 result = func_003FD5F8(object);

    if (result != 0) {
        return result;
    }
    result = func_L00_00531310(argument);
    if (result != 0) {
        return result;
    }
    return func_L00_00543D90(object, output, written, capacity, argument, mode);
}
