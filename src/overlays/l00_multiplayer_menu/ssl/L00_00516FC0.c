/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004DB1C0 (src/levels/39_multiplayer_menu/L39_004DB168.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    void *data;
    s32 size;
} S_004DB168;

extern void libc_memset(void *, s32, s32);

extern void *crypto_malloc(s32);
extern void *func_L00_004FAD00(void *, s32, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* grow a buffer holder to n bytes (zeroing the new bytes when they fit); 0 on failure */
s32 func_L00_00516FC0(S_004DB168 *p, s32 n) {
    void *d;
    if (p->f0 < n) {
        if (n <= p->size) {
            libc_memset((u8 *)p->data + p->f0, 0, n - p->f0);
        } else {
            if (p->data == 0) {
                d = crypto_malloc(n + 0x10);
            } else {
                d = func_L00_004FAD00(p->data, n + 0x10, p->size);
            }
            if (d == 0) {
                ERR_put_error(7, 0x64, 0x21, 0, 0);
                n = 0;
                goto end;
            }
            p->size = n + 0x10;
            p->data = d;
        }
    }
    p->f0 = n;
end:
    return n;
}
