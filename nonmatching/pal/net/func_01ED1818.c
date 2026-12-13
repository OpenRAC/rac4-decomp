/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 1/784 (1 words differ).
 * First differing word at +0xB0.
 * Review the control flow and delay slots.
 * Reproduce with python3 tools/check_func.py --version pal func_01ED1818 nonmatching/pal/net/func_01ED1818.c --diff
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
typedef struct {
    void *p;
    s32 len;
} Ent;
typedef struct {
    Ent entries[8];
    s32 total;
    s32 count;
} Iov;
typedef struct {
    u32 bits[8];
    s32 f20;
    s32 f24;
} Bitmap;
typedef struct {
    s32 status;
    u32 type;
    Bitmap map;
} Request;

extern Api *D_00167F3C;
extern Chan *func_01ED2458(Sess *);
extern u16 *func_01ED0BE0(Sess *, u32);
extern void func_01ED3B08(void *);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01E9FFD8(Bitmap *, s32);
extern s32 func_01EA0EB8(s8, u8 *, u8 *, void *);

s32 func_01ED1818(Sess *s, s32 unused1, s32 unused2, Packet *p) {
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
    u32 old, index;
    u32 i;
    Chan *c;
    u16 *row;

    if (s == NULL) {
        return -1;
    }
    if (!p)
        return -1;
    c = func_01ED2458(s);
    if (c == NULL) {
        return -1;
    }
    if (c->f0 <= p->f4)
        return -1;
    D_00167F3C->f14(s->f474, &local);
    D_00167F3C->f18(s->f474, &remote);
    if (local != 0xFFFE && local == remote) {
        row = func_01ED0BE0(s, p->f2);
        if (row == NULL) {
            return 8;
        }
        index = c->f14;
        i = c->f14;
        while ((old = i, --i, old != 0)) {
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
                index = i;
                found = 0;
                break;
            } else if (p->f0 == c->f90[i].f8) {
                index = i;
                found = 1;
                break;
            }
        }
        if (found == 0) {
            goto done;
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
        count = ++iov.count;
        iov.total += sizeof(*p);
        if (count < 8) {
            iov.entries[count].len = sizeof(flag);
            iov.entries[count].p = flag;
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
    }
done:
    return 8;
}
