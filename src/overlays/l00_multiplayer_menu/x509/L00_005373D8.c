#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
} Type1;

extern void *crypto_malloc(s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* Allocates an 8 byte item and initialises it, or reports an error if the allocation fails. */
void *func_L00_005373D8(void) {
    Type1 *p = crypto_malloc(8);

    if (p == NULL) {
        s32 err[12];
        s32 *errp = &err[0];
        err[11] = 0xD6;
        ERR_put_error(0xD, 0x77, 0x21, 0, 0);
        return NULL;
    }

    p->f0 = -1;
    p->f4 = 0;
    return p;
}
