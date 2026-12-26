/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern char class_2034_interface;

/* Return the address and write its size only when the second argument is zero. */
void *class_2034_get_interface(long a1, long selector, int *out_size)
{
    if (selector) return 0;
    *out_size = 4;
    return &class_2034_interface;
}
