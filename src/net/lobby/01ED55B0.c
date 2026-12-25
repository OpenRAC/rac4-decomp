/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct { s32 w[12]; } Info;
extern u8 D_001B7690[];
extern void *libc_memcpy(void *, const void *, u32);
/* Copies the 48-byte block at source into D_001B7690. */
void func_01ED55B0(Info *source) {
    Info t = *source;
    libc_memcpy(D_001B7690, &t, sizeof(t));
}
