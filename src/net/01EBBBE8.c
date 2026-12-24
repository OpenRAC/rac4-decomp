/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad[0x198];
    s8 *rows;
} Table;

/* Finds a free slot in the three-entry row for n and swaps it with another row. */
s32 func_01EBBAF8(Table *o, s8 n, s8 *cnt) {
    s8 *row;
    s8 *q;
    s32 i;
    s32 k;
    s32 idx;
    s8 j;
    row = o->rows + n * 3;
    for (i = 0; i < 3; i++) {
        if (row[i] == -1) {
            q = row;
            for (j = 0; j < n; j++) {
                q = o->rows + j * 3;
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

static __inline__ u8 is_odd(s8 n)
{
    return n & 1;
}

/* Link entry n into the table; when it got fewer than two links, free one link of each of two earlier rows and try again. */
s32 func_01EBBBE8(Table *t, s8 n)
{
    s8 index[2];
    s8 *row[2];
    s8 count = 0;
    s32 error;
    s32 links;
    s32 i, j, k;
    s8 *other;

    error = func_01EBBAF8(t, n, &count);
    if (error)
        return error;
    if (count < 2 && n > 0) {
        if (!is_odd(n)) {
            index[0] = n / 2;
            index[1] = n >> 2;
        } else {
            index[0] = n / 3;
            index[1] = n / 5;
        }
        row[0] = t->rows + index[0] * 3;
        row[1] = t->rows + index[1] * 3;
        links = count;
        for (i = 0; links < 2 && i < 2; i++) {
            for (j = 0; j < 3; j++) {
                if (row[i][j] != -1) {
                    other = t->rows + row[i][j];
                    for (k = 0; k < 3; k++) {
                        if (other[k] == index[i]) {
                            other[k] = -1;
                            break;
                        }
                    }
                    row[i][j] = -1;
                    links++;
                    break;
                }
            }
        }
        error = func_01EBBAF8(t, n, &count);
        if (error)
            return error;
    }
    return 0;
}
