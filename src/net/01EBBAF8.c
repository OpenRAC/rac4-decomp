/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Obj198 { u8 pad[0x198]; s8 *f198; } Obj198;

/* Finds a free slot in the three-entry row for n and swaps it with another row. */
s32 func_01EBBAF8(Obj198 *o, s8 n, u8 *cnt) {
    s8 *row;
    s8 *q;
    s8 *base;
    s32 i;
    s32 k;
    s32 idx;
    s8 j;
    row = o->f198 + n * 3;
    for (i = 0; i < 3; i++) {
        if (row[i] == -1) {
            q = row;
            for (j = 0; j < n; j++) {
                q = o->f198 + j * 3;
                if (q != row) {
                    idx = -1;
                    for (k = 0; k < 3; k++) {
                        if (q[k] == -1) {
                            if (idx == -1) {
                                idx = k;
                            }
                        } else if (q[k] == n) {
                            idx = -1;
                            break;
                        }
                    }
                    if (idx != -1) {
                        row[i] = j;
                        q[idx] = n;
                        (*cnt)++;
                        break;
                    }
                }
            }
        }
    }
    return 0;
}
