/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef s32 (*PalArrayCompare)(const void *, const void *);
typedef struct {
    const char *first;
    const char *second;
} PalStringPair;

extern s32 libc_strcmp(const char *, const char *);

/* Compares the short names of two objects given as pointers to pointers. */
s32 sn_cmp(const PalStringPair **left, const PalStringPair **right)
{
    return libc_strcmp((*left)->first, (*right)->first);
}
