/* Not matching yet: SIZE ours 228 / retail 240 (tools/try_func.py func_0011E858 --diff). Not part of the build. */
/* cflags: -fno-opt-stack -fno-thread-jumps */
s8 *func_0011E858(s8 *tab, s8 *fmt) {
    s32 c;
    s32 v;
    s32 n;
    s32 ch;
    s32 r;
    s8 *q;

    c = *fmt++;
    if (c == '^') {
        c = *fmt++;
        v = 1;
    } else {
        v = 0;
    }

    n = 0xFF;
    q = tab + 0xFF;
    do {
        *q = v;
        q--;
        n--;
    } while (n >= 0);

    if (c == 0) {
        return fmt - 1;
    }

    v = 1 - v;
    for (;;) {
    store:
        tab[c] = v;
        ch = *fmt;
    read:
        fmt++;
        if (ch == '-') {
            r = *fmt;
            if (r == ']' || r < c) {
                c = '-';
                goto store;
            }
            fmt++;
            do {
                c++;
                tab[c] = v;
            } while (c < r);
            ch = *fmt;
            goto read;
        }
        if (ch < 0x2E) {
            if (ch == 0) {
                return fmt - 1;
            }
            c = ch;
            tab[c] = v;
            ch = *fmt;
            goto read;
        } else {
            if (ch == 0x5D) {
                return fmt;
            }
            c = ch;
            tab[c] = v;
            ch = *fmt;
            goto read;
        }
    }
}
