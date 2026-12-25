/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; } Pair;
typedef struct { s32 w[5]; } Blk;
extern Pair D_001B7908;
extern Pair D_001B7910;
extern Blk D_001B7918;
extern void *libc_memset(void *, s32, u32);
extern s32 net_get_scratch(void);
extern void func_01ED93E8(void);
/* Zeroes the slot system's globals, gets the scratch buffer and installs the message handler. */
void func_01ED9420(void) {
    libc_memset(&D_001B7908, 0, sizeof(Pair));
    D_001B7908.f0 = 0;
    D_001B7908.f4 = 0;
    libc_memset(&D_001B7910, 0, sizeof(Pair));
    D_001B7910.f0 = net_get_scratch();
    D_001B7910.f4 = net_get_scratch();
    libc_memset(&D_001B7918, 0, sizeof(Blk));
    func_01ED93E8();
}
