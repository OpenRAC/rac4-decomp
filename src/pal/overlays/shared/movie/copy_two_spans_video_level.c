#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern void *libc_memcpy(void *, const void *, unsigned int);

/* Copies two source spans into two destination spans, filling the first destination first.
   Returns the number of bytes copied, or 0 when they do not fit. From rac2-decomp's func_00350460. */
int copy_two_spans_video_level(char *dst1, int pos, char *dst2, int size, char *src1, int len1, char *src2, int len2)
{
    int rest;
    if (pos + size < len1 + len2)
        return 0;
    if (len1 >= pos) {
        libc_memcpy(dst1, src1, pos);
        libc_memcpy(dst2, src1 + pos, len1 - pos);
        libc_memcpy(dst2 + len1 - pos, src2, len2);
    } else {
        rest = pos - len1;
        if (len2 >= rest) {
            libc_memcpy(dst1, src1, len1);
            libc_memcpy(dst1 + len1, src2, rest);
            libc_memcpy(dst2, src2 + pos - len1, len2 - rest);
        } else {
            libc_memcpy(dst1, src1, len1);
            libc_memcpy(dst1 + len1, src2, len2);
        }
    }
    return len1 + len2;
}
