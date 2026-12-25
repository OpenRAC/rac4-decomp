/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef s32 (*PalArrayCompare)(const void *, const void *);
typedef struct {
    const char *first;
    const char *second;
} PalStringPair;

extern s32 libc_strcmp(const char *, const char *);

void *func_L00_0051D060(const void *key, void *base, s32 count, s32 stride, PalArrayCompare compare)
{
    s32 first;
    s32 last;
    if (count == 0) {
        return NULL;
    }
    first = 0;
    last = count;
    while (first < last) {
        s32 middle = (first + last) / 2;
        void *item = (u8 *)base + middle * stride;
        s32 order = compare(key, item);
        if (order < 0) {
            last = middle;
        } else if (order > 0) {
            first = middle + 1;
        } else {
            return item;
        }
    }
    return NULL;
}

/* Compares the short names of two objects given as pointers to pointers. */
s32 func_L00_0051D148(const PalStringPair **left, const PalStringPair **right)
{
    return libc_strcmp((*left)->first, (*right)->first);
}

s32 ln_cmp(const PalStringPair **left, const PalStringPair **right)
{
    return libc_strcmp((*left)->second, (*right)->second);
}
