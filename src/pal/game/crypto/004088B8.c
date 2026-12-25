/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_005088D0. */
#include "common.h"

extern u8 D_003CD188[];

/* Scans the null-terminated list up to the owner record tagged D_003CD188 for key. Returns 0
   when key is absent or the second list already ends in an owner record; else the match count
   plus the stop index plus 2, with the second list's length in *other_length. */
s32 func_004088B8__pal(void ***list, void ***other_list, void *key, s32 *other_length) {
    s32 i;
    s32 matches;
    void *t;

    i = 0;
    matches = 0;
    for (; *list != 0; list++, i++) {
        t = **list;
        if (t == key) {
            matches++;
        }
        if (t == D_003CD188) {
            break;
        }
    }
    if (matches == 0) {
        return 0;
    }
    matches += i + 2;
    i = 0;
    if (other_list != 0) {
        for (; other_list[i] != 0; i++) {
        }
        if (*other_list[i - 1] == D_003CD188) {
            return 0;
        }
    }
    *other_length = i;
    return matches;
}
