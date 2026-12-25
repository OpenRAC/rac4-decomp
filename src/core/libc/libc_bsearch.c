/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

/* Binary searches a sorted array of nmemb elements for the key and returns the matching element,
   or null. */
void *libc_bsearch(void *key, u8 *base, u32 count, u32 size, s32 (*compare)(void *, void *)) {
    u32 low = 0;
    u32 high = count;
    u32 mid;
    u8 *element;
    s32 r;

    if (count == 0) {
        return 0;
    }
    if (size == 0) {
        return 0;
    }
    while (low < high) {
        mid = (low + high) >> 1;
        element = base + mid * size;
        r = compare(key, element);
        if (r < 0) {
            high = mid;
        } else if (r > 0) {
            low = mid + 1;
        } else {
            return element;
        }
    }
    return 0;
}
