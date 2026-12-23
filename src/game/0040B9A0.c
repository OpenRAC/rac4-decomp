/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { unsigned char *data; int len; } S;
extern int func_0040BB20(int, int, int, S *);

/* Encodes a 16 bit value as an unsigned INTEGER through func_0040BB20. A null pointer encodes
 * nothing.
 * Parameters: a0, a1 and a2 the output, type and flag, p the value. Returns 0 or the encoder
 * error. */
int func_0040B9A0(int out, int type, int flag, unsigned short *p)
{
    S b;
    unsigned char tmp[2];
    int r = 0;
    if (p != 0) {
        tmp[1] = *(unsigned char *)p;
        tmp[0] = *p >> 8;
        b.data = tmp;
        b.len = 2;
        r = func_0040BB20(out, type, flag, &b);
    }
    return r;
}
