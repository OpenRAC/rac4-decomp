/* Not matching yet: BYTES 1/240 (tools/try_func.py func_0011E858 --diff). Not part of the build. */
// Fills a 256-byte scan-set table from a bracket spec (leading 0x5E negates, 0x2D gives ranges); returns the pointer past the closing 0x5D.
char *func_0011E858(char *tab, char *fmt) {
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
                c = 0x2D;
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
