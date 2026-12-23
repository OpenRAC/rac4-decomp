/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    void *f0;
    void *f4;
} Pair;

extern char D_003CD228[];
extern s32 func_003FE8B0(void *, void **, s32);
extern s32 func_00413168__pal(void *, s32, void *, Pair *, s32, void *);
extern s32 func_003FE6F0(void *, s32, void *);

s32 func_00408D28__pal(void *object, s32 arg1)
{
    u64 keys[2];
    Pair pair;
    void *record;
    s32 result;

    result = func_003FE8B0(object, &record, 0x10);
    if (result == 0) {
        pair.f0 = &keys[0];
        pair.f4 = &keys[1];
        result = func_00413168__pal(record, arg1, keys, &pair, 2, object);
        if (result == 0) {
            result = func_003FE6F0(object, (s32)D_003CD228, record);
        }
    }
    return result;
}
