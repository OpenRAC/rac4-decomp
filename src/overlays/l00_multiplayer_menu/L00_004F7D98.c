/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

typedef struct {
    s32 f0;
    s64 f8;
    s32 f10;
} Type1 __attribute__((aligned(16)));

extern s64 (*D_00466864)(void *, Type1 *, Type1 *);

// Calls the installed callback and copies both records to the supplied outputs on success.
s64 func_L00_004F7D98(void *arg0, s32 *arg1, s32 *arg2, s64 *arg3, s32 *arg4, s32 *arg5, s64 *arg6) {
    Type1 first;
    Type1 second;
    s64 result;

    if (D_00466864 == 0) {
        func_L00_004F84C8(26, 123, 14, 0, 0);
        return 0;
    }

    result = D_00466864(arg0, &first, &second);
    if (result == 1) {
        if (arg1 != 0) {
            *arg1 = first.f0;
        }
        if (arg2 != 0) {
            *arg2 = first.f10;
        }
        if (arg3 != 0) {
            *arg3 = first.f8;
        }
        if (arg4 != 0) {
            *arg4 = second.f0;
        }
        if (arg5 != 0) {
            *arg5 = second.f10;
        }
        if (arg6 != 0) {
            *arg6 = second.f8;
        }
    }

    return result;
}
