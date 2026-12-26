/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { u8 data[0x400]; s32 f400; } StringPairList;
extern void *libc_memset(void *, s32, u32);
// Clears the trailing word and the first 0x400 bytes.
void *string_pair_list_init(StringPairList *p) {
    p->f400 = 0;
    return libc_memset(p, 0, 0x400);
}
