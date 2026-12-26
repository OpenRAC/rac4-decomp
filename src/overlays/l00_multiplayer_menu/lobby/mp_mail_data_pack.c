#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_strcpy(void *, void *);
extern s32 libc_strlen(u8 *);

/* walks five records: copies each from its slot unless it is already in place, then skips its string */
s32 mp_mail_data_pack(u8 *base) {
    u8 *p = base + 4;
    s32 i = 0;
    s32 off = 4;
    u8 *q;
    s32 n;

    do {
        n = 4;
        q = (i > n) ? 0 : base + off;
        if (q != p) {
            libc_strcpy(p, q);
        }
        i++;
        off += 0x18;
        n = libc_strlen(p);
        p += n + 1;
    } while (i < 5);
    return p - base;
}
