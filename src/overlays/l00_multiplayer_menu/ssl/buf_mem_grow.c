/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004DB1C0 (src/levels/39_multiplayer_menu/L39_004DB168.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    s32 length;
    void *buffer;
    s32 max;
} BufMem;

extern void libc_memset(void *, s32, s32);

extern void *crypto_malloc(s32);
extern void *crypto_realloc(void *, s32, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* grow a buffer holder to n bytes (zeroing the new bytes when they fit); 0 on failure */
s32 buf_mem_grow(BufMem *p, s32 n) {
    void *d;
    if (p->length < n) {
        if (n <= p->max) {
            libc_memset((u8 *)p->buffer + p->length, 0, n - p->length);
        } else {
            if (p->buffer == 0) {
                d = crypto_malloc(n + 0x10);
            } else {
                d = crypto_realloc(p->buffer, n + 0x10, p->max);
            }
            if (d == 0) {
                ERR_put_error(7, 0x64, 0x21, 0, 0);
                n = 0;
                goto end;
            }
            p->max = n + 0x10;
            p->buffer = d;
        }
    }
    p->length = n;
end:
    return n;
}
