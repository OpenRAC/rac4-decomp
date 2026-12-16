/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* C from the PAL source L00_00533118 (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "pal/menu_record_validation.h"

extern s32 func_L00_00543B88(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00543688(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00543CF8(Node *, void *, s32 *, s32, Node *, s32);
extern s32 func_L00_00543D90(Node *, void *, s32 *, s32, Node *, s32);


s32 func_L00_00532910(Node *object, void *output, s32 *written, s32 capacity, const void *input, s32 length, Node *argument, s32 mode)
{
    s32 result = func_003FD5F8(object);

    if (result != 0) {
        return result;
    }
    result = func_L00_00530E10(argument);
    if (result != 0) {
        return result;
    }
    return func_L00_00543688(object, output, written, capacity, input, length, argument, mode);
}
