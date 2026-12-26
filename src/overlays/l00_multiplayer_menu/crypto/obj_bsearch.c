/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Binary search: returns the element of base[0..n) that cmp(key, elem) reports equal, or NULL. */
void *obj_bsearch(void *key, u8 *base, s32 n, s32 size, s32 (*cmp)(void *, void *)) {
    s32 lo, hi, mid, r;
    u8 *p;

    if (n == 0) {
        return NULL;
    }
    lo = 0;
    hi = n;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        p = base + mid * size;
        r = cmp(key, p);
        if (r < 0) {
            hi = mid;
        } else if (r > 0) {
            lo = mid + 1;
        } else {
            return p;
        }
    }
    return NULL;
}
