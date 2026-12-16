/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    char *first;
    char *second;
} StringPair;

extern s32 func_0011A8A0(char *left, char *right);

/* Compare two list entries by their second string. */
s32 func_L00_005065C0(StringPair **left, StringPair **right)
{
    return func_0011A8A0((*left)->second, (*right)->second);
}
