/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_record_validation.h"

extern s32 func_L00_0055C2D0(const void *, const void *, s32, Node **);
extern s32 func_L00_0055C598(const void *, const void *, s32, Node **);

s32 func_L00_0055C4B8(const void *input, const void *parameters, Node **result)
{
    return func_L00_0055C2D0(input, parameters, 16, result);
}

s32 func_L00_0055C780(const void *input, const void *parameters, Node **result)
{
    return func_L00_0055C598(input, parameters, 16, result);
}
