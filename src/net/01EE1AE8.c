/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
} Tag;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u32 f18;
    u8 pad1C[0x38];
    u32 f54;
    u8 f58[0x1B0];
    u8 f208[0x100];
} Certificate;

extern char D_0019A9A0[];
extern char D_0019AA70[];
extern s32 func_01EE1808(Tag *, u8 *);
extern s32 func_01EE1DD8(Certificate *, u8 *, s32);
extern void func_01EB0D18(const void *, s32, void *);
extern void func_01EB1040(const void *, s32, void *);
extern void func_01EB1B30(const void *, s32, void *);
extern void func_01EB30C8(const void *, s32, void *, s32);
extern s32 func_01EE1550(const void *, s32);
extern void func_0011EAA0(char *, s32, char *);
extern void *func_0011A370(void *, const void *, u32);

/* Reads a signed certificate: its body, whose digest is made with the method that the body names, then the name of the
 * signature's method and the signature, which goes to the end of its field. Returns the length, or 0 when it is wrong. */
s32 func_01EE1AE8(Certificate *cert, u8 *p, s32 length) {
    Tag tag;
    u32 unread[8]; /* never used: the frame has room for it */
    u8 *body;
    s32 size, used, n, read;
    u32 kind, method;

    n = func_01EE1808(&tag, p);
    p += n;
    used = n;
    if (tag.f0 != 0x30) {
        return 0;
    }
    body = p;
    n = func_01EE1808(&tag, p);
    p += n;
    used += n;
    if (tag.f0 != 0x30) {
        return 0;
    }
    size = n + tag.f10;
    read = func_01EE1DD8(cert, p, tag.f10);
    if (read != tag.f10) {
        return 0;
    }
    p += read;
    used += read;
    switch (cert->f18) {
    case 1:
        func_01EB0D18(body, size, cert->f58);
        break;
    case 2:
        func_01EB1040(body, size, cert->f58);
        break;
    case 3:
        func_01EB1B30(body, size, cert->f58);
        break;
    case 4:
        func_01EB30C8(body, size, &cert->f54, 20);
        break;
    default:
        return 0;
    }
    n = func_01EE1808(&tag, p);
    p += n;
    used += n;
    if (tag.f0 != 0x30) {
        goto wrong;
    }
    n = func_01EE1808(&tag, p);
    p += n;
    used += n;
    if (tag.f0 != 6) {
        goto wrong;
    }
    method = func_01EE1550(p, tag.f10);
    /* FAKEMATCH: an empty barrier. On the disc an insn that leaves no code takes an issue slot of sched2 in front of this step, so
     * the load of tag.f10 goes before the first constant of the switch; no C form gives one there. */
    __asm__("");
    p += tag.f10;
    used += tag.f10;
    switch (method) {
    case 8:
        kind = 1;
        break;
    case 9:
        kind = 2;
        break;
    case 10:
        kind = 3;
        break;
    case 11:
        kind = 4;
        break;
    default:
        return 0;
    }
    if (kind != cert->f18) {
        cert->f14 = (cert->f14 & ~0x10) | 8;
    }
    n = func_01EE1808(&tag, p);
    p += n;
    used += n;
    if (tag.f0 != 5) {
        func_0011EAA0(D_0019A9A0, 0x300, D_0019AA70);
    }
    p += tag.f10;
    used += tag.f10;
    /* FAKEMATCH: the same behind this step: the insns of the next call keep their order only when sched2 ends its block here. */
    __asm__("");
    n = func_01EE1808(&tag, p);
    p += n;
    used += n;
    if (tag.f0 == 3) {
        func_0011A370(&cert->f208[0x100 - tag.f10], p, tag.f10);
    } else {
    wrong:
        return 0;
    }
    used += tag.f10;
    return used == length ? used : 0;
}
