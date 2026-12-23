/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef s32 (*PalArrayCompare)(const void *, const void *);
typedef struct {
    const char *first;
    const char *second;
} PalStringPair;

extern s32 func_0011A8A0(const char *, const char *);

s32 func_L00_0051CC48(const PalStringPair **left, const PalStringPair **right)
{
    return func_0011A8A0((*left)->first, (*right)->first);
}
