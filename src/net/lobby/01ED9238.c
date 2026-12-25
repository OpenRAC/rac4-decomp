/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_01ED9230();
extern void func_01EDA950();

/* Runs the two helpers on the owner's object when the argument and its field are set, else returns -0x15. */
s32 func_01ED9238(s32 *field) {
    s32 *p;
    s32 s;

    if (field == 0) {
        return -0x15;
    }
    if (field[1] == 0) {
        return -0x15;
    }
    p = (s32 *)field[0];
    s = p[1];
    if ((u32)p[6] >= 2) {
        func_01EDA950(s);
        func_01ED9230(s, field[1]);
    } else {
        func_01EDA950(s);
        func_01ED9230(s, field[1]);
    }
    return 0;
}
