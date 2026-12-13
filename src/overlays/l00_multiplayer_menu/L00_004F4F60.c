/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004B9160. */
#include "common.h"

typedef struct Type1 Type1;

extern s32 func_L00_004FFB20(Type1 *handle, void *buffer, s32 length);
extern s32 *func_L00_00566230(void);
extern s32 func_L00_004F53C0(s32 error);

s32 func_L00_004F4F60(Type1 *handle, u8 *buffer, s32 length)
{
    s32 remaining;
    s32 count;

    for (remaining = length; remaining > 0; remaining -= count, buffer += count) {
        count = func_L00_004FFB20(handle, buffer, remaining);
        if (count < 0) {
            if (*func_L00_00566230() == 0x71) {
                return func_L00_004F53C0(*func_L00_00566230());
            }
            return -0x262;
        }
        if (count == 0) {
            break;
        }
    }
    return length - remaining;
}
