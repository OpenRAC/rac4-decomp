/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern char D_003CD440[];
extern s32 func_00408490(void *, u32 **, char *);
extern s32 func_003FE8B0(void *, u32 **, s32);

s32 func_00408DA8__pal(u32 **out, void *object)
{
    u32 *key;
    s32 result;

    result = func_00408490(object, &key, D_003CD440);
    if (result != 0) {
        return result;
    }
    result = func_003FE8B0(object, out, 0x10);
    if (result != 0) {
        return result;
    }
    (*out)[0] = key[0];
    (*out)[1] = key[1];
    (*out)[2] = key[2];
    (*out)[3] = key[3];
    return result;
}
