#include "common.h"
#include "names/core.h"

// Fills a 256-byte scan-set table from a bracket spec (0x5E negates, 0x2D ranges); returns past the 0x5D. The do/while(0) keeps the disc's branch target.
char *libc_sccl(char *tab, char *fmt) {
    s32 c, n, v;

    c = *fmt++;
    if (c == 0x5E) {
        v = 1;
        c = *fmt++;
    } else {
        v = 0;
    }
    for (n = 0; n < 256; n++) {
        tab[n] = v;
    }
    if (c == 0) {
        return fmt - 1;
    }
    v = 1 - v;
    for (;;) {
        tab[c] = v;
    again:
        n = *fmt++;
        switch (n) {
        case 0:
            return fmt - 1;
        case 0x2D:
            n = *fmt;
            if (n == 0x5D || n < c) {
                do {
                    c = 0x2D;
                } while (0);
                break;
            }
            fmt++;
            do {
                tab[++c] = v;
            } while (c < n);
            goto again;
        case 0x5D:
            return fmt;
        default:
            c = n;
            break;
        }
    }
}
