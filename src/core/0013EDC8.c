/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[0x828];
    s32 f828;
    s32 f82C;
    u8 pad830[0x848 - 0x830];
    s32 f848;
    s32 f84C;
} Type1;

extern void func_0013EFD8();
extern long func_0013EC48();

static __inline__ void send(Type1 *p, u32 cmd)
{
    u32 m;

    *(volatile u32 *)0x10002000 = cmd;
    m = cmd & 0xF0000000;
    p->f82C = m;
    if (m == 0x20000000 || m == 0x30000000 || m == 0x40000000) {
        p->f828 = 0;
    } else {
        p->f828 = 1;
    }
}

/* Returns the next n bits of the video stream and advances past them. */
u32 func_0013EDC8(Type1 *p, s32 n)
{
    u32 bits;

    func_0013EFD8(p);
    if (p->f828 != 0 || p->f84C < n) {
        send(p, 0x40000000);
        p->f848 = func_0013EC48(p);
    }
    bits = (u32)p->f848 >> (0x20 - n);
    p->f84C = 0x20;
    send(p, n | 0x40000000);
    p->f848 = func_0013EC48(p);
    return bits;
}
