/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"

typedef struct {
    char *first;
    char *second;
} StringPair;

extern s32 libc_strcmp(char *left, char *right);

/* Compare two list entries by their second string. */
s32 func_L00_005065C0(StringPair **left, StringPair **right)
{
    return libc_strcmp((*left)->second, (*right)->second);
}
