/* cflags: @ee296 -O1 -G0 */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xBC];
    s32 fBC;
    char _pC0[0x4];
    s32 fC4;
    s32 fC8;
};

/* Moves the first visible row up (direction -1) or down (direction 1) by the given amount,
   clamped to the rows. */
void func_01F02AE0(Type1 *table, s32 direction, s32 amount) {
    if (direction == -1) {
        s32 v = table->fC8 - amount;
        if (v < 0) {
            v = 0;
        }
        table->fC8 = v;
    } else if (direction == 1) {
        s32 v = table->fC8;
        s32 b = table->fBC;
        s32 c = table->fC4;
        s32 lim;
        v += amount;
        lim = c - b;
        table->fC8 = v < lim ? v : lim;
    }
}
