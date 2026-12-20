/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004F9C00. */
#include "common.h"

typedef struct {
    s32 length;
    s32 type;
    char *data;
} S;

extern s32 D_L00_004A3010[8];
extern s32 D_L00_004A3030[8];

s32 func_L00_00535F10__pal(s32 arg0) {
    S *d = (S *)arg0;
    char *a;
    s32 n, i, l, o;

    if (d->type != 0x17) {
        return 0;
    }
    l = d->length;
    a = d->data;
    o = 0;
    if (l < 11) {
        goto err;
    }
    for (i = 0; i < 6; i++) {
        if ((i == 5) && ((a[o] == 'Z') || (a[o] == '+') || (a[o] == '-'))) {
            i++;
            break;
        }
        if ((a[o] < '0') || (a[o] > '9')) {
            goto err;
        }
        n = a[o] - '0';
        if (++o > l) {
            goto err;
        }
        if ((a[o] < '0') || (a[o] > '9')) {
            goto err;
        }
        n = (n * 10) + a[o] - '0';
        if (++o > l) {
            goto err;
        }
        if ((n < D_L00_004A3010[i]) || (n > D_L00_004A3030[i])) {
            goto err;
        }
    }
    if (a[o] == 'Z') {
        o++;
    } else if ((a[o] == '+') || (a[o] == '-')) {
        o++;
        if (o + 4 > l) {
            goto err;
        }
        for (i = 6; i < 8; i++) {
            if ((a[o] < '0') || (a[o] > '9')) {
                goto err;
            }
            n = a[o] - '0';
            o++;
            if ((a[o] < '0') || (a[o] > '9')) {
                goto err;
            }
            n = (n * 10) + a[o] - '0';
            if ((n < D_L00_004A3010[i]) || (n > D_L00_004A3030[i])) {
                goto err;
            }
            o++;
        }
    }
    return (o == l);
err:
    return 0;
}
