/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u16 id; u16 f2; } Id_4;
typedef struct { s32 f0; u32 n; Id_4 *ids; } Tbl_c;
extern s32 func_01EABF38(void **arg0);
extern void func_01EACB98(s32 idx, void *p);

/* For each bit set in the arg1-byte mask, removes table entry arg2 + bit number if it holds id arg3, else clears
   the bit; 0xDAC2 for a missing mask, an empty table or arg2 past its end. */
s32 func_01EAC688(u8 *arg0, u32 arg1, u32 arg2, u32 arg3, Tbl_c *arg4) {
    u32 i;
    u32 bit;
    u32 idx;
    u8 mask;
    u16 id;

    if (arg0 == NULL) {
        return 0xDAC2;
    }
    if (arg4 == NULL) {
        func_01EABF38((void **)&arg4);
    }
    if (arg4->f0 == 0 || arg2 >= arg4->n) {
        return 0xDAC2;
    }
    for (i = 0; i < arg1; i++) {
        u8 *p;
        idx = i * 8 + arg2;
        for (bit = 0, p = arg0 + i; bit < 8; bit++, idx++) {
            mask = 1 << bit;
            if (*p & mask) {
                id = idx;
                if (id <= arg4->n - 1) {
                    if (arg4->ids[id].id == arg3) {
                        func_01EACB98(id, arg4);
                    } else {
                        *p &= ~mask;
                    }
                } else {
                    *p &= ~mask;
                }
            }
        }
    }
    return 0;
}
