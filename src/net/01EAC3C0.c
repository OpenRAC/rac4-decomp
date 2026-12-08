/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u16 id; u16 f2; } Id_4;
typedef struct { s32 f0; u32 n; Id_4 *ids; } Tbl_c;
extern s32 func_01EABF38(void **arg0);

/* For each bit set in the arg1-byte mask, writes the table entry of index arg2 + bit number (0xFFFF past the end)
   to arg3 and stores the number written in arg4; an empty table or arg2 past its end gives a single 0xFFFF. */
void func_01EAC3C0(u8 *arg0, u32 arg1, u32 arg2, u16 *arg3, u32 *arg4, Tbl_c *arg5) {
    u16 n;
    u32 i;
    u32 bit;
    u16 id;
    u32 idx;
    u8 mask;

    if (arg0 == NULL) {
        return;
    }
    if (arg5 == NULL) {
        func_01EABF38((void **)&arg5);
    }
    if (arg5->f0 == 0 || arg2 >= arg5->n) {
        *arg3 = 0xFFFF;
        *arg4 = 1;
        return;
    }
    n = 0;
    for (i = 0; i < arg1; i++) {
        idx = i * 8 + arg2;
        for (bit = 0; bit < 8; bit++, idx++) {
            mask = 1 << bit;
            if (arg0[i] & mask) {
                id = idx;
                if (id >= arg5->n) {
                    arg3[n] = 0xFFFF;
                } else {
                    arg3[n] = arg5->ids[id].id;
                }
                n++;
            }
        }
    }
    *arg4 = n;
}
