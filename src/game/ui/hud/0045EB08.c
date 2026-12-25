/* cflags: -G0 */
#include "common.h"

typedef struct { u16 id; char _p2[6]; } E;
extern E *D_0023F440;
/* Returns the index of an id in the table at D_0023F440. A missing id gives the index of the
   0xFFFF terminator, and -1 is returned from index 0x400 up. */
s32 func_0045EB08(s32 id) {
    s32 i;
    for (i = 0; D_0023F440[i].id != 0xFFFF && D_0023F440[i].id != id; i++) {
    }
    if (i >= 0x400) {
        return -1;
    }
    return i;
}
