/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: BYTES 517/784 (168 words differ).
 *
 * Initializes both callback outputs before any provider can return without writing them.
 *
 * Best defined draft: p3.c, BYTES 517/784. The 0xF0-byte frame and scalar peer output locations match retail. The two sentinel stores, prologue scheduling and channel register assignment alter the initial block; the reverse slot scan and IOV setup also schedule differently. p1 and p2 each emitted 792 bytes, and the peer-array formulation p4 changed the frame to 0x100.
 *
 * D_00167F3C is published at PAL 00167FBC by 01EB6978. The 0x14 and 0x18 providers (01EB7288 and 01EB72B0) can return before writing their output on a null handle. Retail reads both outputs without testing callback status; the draft initializes both. The 0x70 provider 01EB8B08 writes a word, and retail initializes its destination. The channel constructor 01ED1E10 validates the requested entry count is in 1..256 before storing it at offset 0, and 01ED1328 publishes the resulting channel. That bounds the bitmap extent. The slot table is a 12-byte record array, consistent with the indexed access and 01ED2538. The installing callback table references the method at PAL 01ED2F18?01ED2F20. Shared session/table declarations and the as-yet-unmatched row lookup still need contract reconciliation before integration. No byte match or relocation audit.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_01ED1818 nonmatching/pal/net/func_01ED1818.c --diff
 */
#include "common.h"

typedef struct Type1 Sess;
typedef struct {
    u32 f0;
    void *f4;
    u16 f8;
    u16 fA;
} Slot;
typedef struct Type2 {
    u32 f0;
    u8 pad4[0x10];
    u32 f14;
    u8 pad18[0x60];
    u8 f78;
    u8 pad79[3];
    u32 f7C;
    u8 pad80[0xC];
    u16 *f8C;
    Slot *f90;
} Chan;
struct Type1 {
    u8 pad0[0x474];
    s32 f474;
    u8 pad478[0x10];
    Chan *f488;
};
typedef struct {
    u16 f0;
    u8 f2;
    u8 f3;
    u32 f4;
} Packet;
typedef struct {
    u8 pad0[0x14];
    s32 (*f14)(s32, u16 *);
    s32 (*f18)(s32, u16 *);
    u8 pad1C[0x54];
    s32 (*f70)(s32, u8, u32 *);
} Api;
typedef struct { void *p; s32 len; } Ent;
typedef struct { Ent entries[8]; s32 total; s32 count; } Iov;
typedef struct { u32 bits[8]; s32 f20; s32 f24; } Bitmap;
typedef struct { s32 status; u32 type; Bitmap map; } Request;

extern Api *D_00167F3C;
extern Chan *func_01ED2458(Sess *);
extern u16 *func_01ED0BE0(Sess *, u32);
extern void func_01ED3B08(void *);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01E9FFD8(Bitmap *, s32);
extern s32 func_01EA0EB8(s8, u8 *, u8 *, void *);

// Selects a matching slot and sends the updated session bitmap.
s32 func_01ED1818(Sess *s, s32 unused1, s32 unused2, Packet *p)
{
    u8 flag[2];
    Request request;
    Iov iov;
    Ent *entries;
    s32 *first_length;
    s32 count;
    u16 local;
    u16 remote;
    u32 online;
    u32 found = 0;
    u32 index;
    u32 i;
    Chan *c;
    u16 *row;

    if (s == NULL || p == NULL) {
        return -1;
    }
    c = func_01ED2458(s);
    if (c == NULL || p->f4 >= c->f0) {
        return -1;
    }
    local = 0xFFFE;
    remote = 0xFFFE;
    D_00167F3C->f14(s->f474, &local);
    D_00167F3C->f18(s->f474, &remote);
    if (local == 0xFFFE || local != remote) {
        return 8;
    }
    row = func_01ED0BE0(s, p->f2);
    if (row == NULL) {
        return 8;
    }
    i = c->f14;
    index = i;
    while (i != 0) {
        --i;
        if (row[i] == 0xFFFE) {
            if (index == c->f14 && c->f7C != 0) {
                online = 0;
                D_00167F3C->f70(s->f474, c->f78, &online);
                if (online > c->f14 + 1) {
                    index = i;
                    continue;
                }
            }
            index = i;
            found = 1;
        } else if (p->f0 == row[i]) {
            found = 0;
            break;
        } else if (p->f0 == c->f90[i].f8) {
            index = i;
            found = 1;
            break;
        }
    }
    if (found == 0) {
        return 8;
    }
    row[index] = p->f0;
    c->f90[index].f8 = 0xFFFE;
    func_01ED3B08(c->f90[index].f4);

    flag[1] = 0x1F;
    entries = iov.entries;
    first_length = &entries[0].len;
    iov.count = 0;
    iov.total = 0;
    flag[0] = 0;
    *first_length = sizeof(*p);
    entries[0].p = p;
    count = iov.count + 1;
    iov.total += sizeof(*p);
    iov.count = count;
    if (count < 8) {
        entries[count].len = sizeof(flag);
        entries[count].p = flag;
        iov.total += sizeof(flag);
        iov.count++;
    }
    func_0011A518(&request, 0, sizeof(request));
    request.type = 0x100;
    request.map.f24 = c->f0;
    for (i = 0; i < c->f0; i++) {
        if (c->f8C[i] != 0xFFFE) {
            func_01E9FFD8(&request.map, c->f8C[i]);
        }
    }
    func_01EA0EB8(0x50, (u8 *)s, (u8 *)&request, entries);
    return 8;
}
