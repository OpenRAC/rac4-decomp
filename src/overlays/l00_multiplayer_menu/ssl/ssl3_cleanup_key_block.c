/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct Ssl3State {
    u8 pad[0x184];
    s32 key_block_length;
    void *key_block;
} Ssl3State;
typedef struct SslConnection {
    u8 pad[0x54];
    void *f54;
} SslConnection;

extern void *libc_memset(void *, s32, s32);
extern void func_004FAD28(void *);

/* frees the buffer held by the object's sub-struct and clears its fields */
void ssl3_cleanup_key_block(SslConnection *arg0) {
    Ssl3State *p = arg0->f54;
    if (p->key_block != 0) {
        libc_memset(p->key_block, 0, p->key_block_length);
        func_004FAD28(((Ssl3State *)arg0->f54)->key_block);
        ((Ssl3State *)arg0->f54)->key_block = 0;
    }
    ((Ssl3State *)arg0->f54)->key_block_length = 0;
}
