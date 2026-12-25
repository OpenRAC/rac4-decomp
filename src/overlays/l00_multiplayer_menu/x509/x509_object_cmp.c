/* cflags: -fno-schedule-insns2 */
#include "common.h"
#include "names/levels.h"

extern s32 func_0052D478(s32, s32);

/* Orders two store objects by type, and two certificates by subject name. */
s32 x509_object_cmp(s32 *object_a, s32 *object_b) {
    s32 type = object_a[0];
    s32 diff = type - object_b[0];

    if (diff == 0 && type == 1) {
        diff = func_0052D478(object_a[1], object_b[1]);
    }
    return diff;
}
