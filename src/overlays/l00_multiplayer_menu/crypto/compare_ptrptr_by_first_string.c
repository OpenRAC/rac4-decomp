/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef s32 (*PalArrayCompare)(const void *, const void *);
typedef struct {
    const char *first;
    const char *second;
} PalStringPair;

extern s32 ASN1_STRING_cmp(const char *, const char *);

/* Sort comparison of two objects by their first string, using the ASN.1 string comparison. */
s32 compare_ptrptr_by_first_string(const PalStringPair **left, const PalStringPair **right)
{
    return ASN1_STRING_cmp((*left)->first, (*right)->first);
}
