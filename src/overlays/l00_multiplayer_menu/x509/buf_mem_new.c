#include "common.h"
#include "names/levels.h"

extern void ERR_put_error(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void *crypto_malloc(s32 arg0);

typedef struct {
    s32 length;
    s32 data;
    s32 f8;
} BufMem;

/* Allocates a 12-byte entry, zeroes its three fields and returns it; on allocation failure shows error 7/0x65/0x21 and returns NULL. */
void *buf_mem_new(void) {
    BufMem *p = (BufMem *)crypto_malloc(0xC);

    if (p != 0) {
        p->length = 0;
        p->f8 = 0;
        p->data = 0;
        return p;
    }

    ERR_put_error(7, 0x65, 0x21, 0, 0);
    return 0;
}
