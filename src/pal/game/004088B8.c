/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_005088D0. */
#include "common.h"

extern u8 D_003CD188[];

s32 func_004088B8__pal(void ***list, void ***arr, void *key, s32 *out) {
    s32 i;
    s32 found;
    void *t;

    i = 0;
    found = 0;
    for (; *list != 0; list++, i++) {
        t = **list;
        if (t == key) {
            found++;
        }
        if (t == D_003CD188) {
            break;
        }
    }
    if (found == 0) {
        return 0;
    }
    found += i + 2;
    i = 0;
    if (arr != 0) {
        for (; arr[i] != 0; i++) {
        }
        if (*arr[i - 1] == D_003CD188) {
            return 0;
        }
    }
    *out = i;
    return found;
}
