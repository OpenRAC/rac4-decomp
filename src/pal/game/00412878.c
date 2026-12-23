/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00514CF8. */
#include "common.h"

extern void func_00403308(void *, s32, s32);
extern void func_00403330(void *, void *, s32);
extern void func_00410468(s32 *);
extern s32 func_0040EA70(void *, void *);
typedef struct { s32 cap; s32 n; unsigned long *d; } S;
extern s32 func_004105C0__pal(s32, void *);
extern void func_00410478(void *);
extern s32 func_00403358(void *, void *, s32);

s32 func_00412878__pal(s32 n, S *s) {
    S tmp;
    s32 old;
    s32 len;
    s32 err;
    s32 bytes;
    s32 b2;
    unsigned long *p;
    unsigned long *q;

    if (n <= 0) {
        return 0;
    }
    old = s->n;
    len = old + n;
    if (s->cap < len) {
        bytes = n * 8;
        while (func_00410468((s32 *)&tmp), (err = func_0040EA70(s, &tmp)) == 0 && (err = func_004105C0__pal(len + 1, s)) == 0) {
            func_00403308(s->d, 0, bytes);
            func_00403330((u8 *)s->d + bytes, tmp.d, old * 8);
            p = &s->d[len - 1];
            if (*p == 0 && len > 1) {
                q = p;
                do {
                    q--;
                    len--;
                } while (*q == 0 && len > 1);
            }
            s->n = len;
            break;
        }
        func_00410478(&tmp);
        return err;
    }
    b2 = n * 8;
    func_00403358((u8 *)s->d + b2, s->d, old * 8);
    func_00403308(s->d, 0, b2);
    p = &s->d[len - 1];
    if (*p == 0 && len > 1) {
        q = p;
        do {
            q--;
            len--;
        } while (*q == 0 && len > 1);
    }
    s->n = len;
    return 0;
}
