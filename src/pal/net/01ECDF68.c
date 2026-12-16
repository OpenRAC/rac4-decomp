/* cflags: @ee296 -O2 -G0 */
#include "common.h"

/* Stores a received entry packet: creates or updates the entry, copies its field data and notifies. */

typedef struct {
    char _p0[0x4];
    s32 f4;
    s32 f8;
} Field;

typedef struct {
    u32 f0;
    s32 f4;
    char _p8[0x28 - 0x8];
    Field **f28;
    s32 *f2C;
} Layout;

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 fB;
    s32 fC;
    s32 f10;
    char f14[0x24 - 0x14];
    u8 *f24;
    u8 *f28;
    char _p2C[0x34 - 0x2C];
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 *f40;
    s32 *f44;
    char _p48[0x50 - 0x48];
} Entry;

typedef struct {
    char _p0[0x120];
    s32 f120;
    char _p124[0x138 - 0x124];
    struct Owner *f138;
    char _p13C[0x16C - 0x13C];
    Layout *f16C;
    char _p170[0x17C - 0x170];
    Entry **f17C;
} Ctx;

typedef struct Owner {
    char _p0[0x404];
    s32 f404;
    char _p408[0x460 - 0x408];
    s32 f460;
} Owner;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    char _p5;
    s16 f6;
    u16 f8;
    char _pA[0xC - 0xA];
    s32 fC;
    s32 f10;
    char f14[0x24 - 0x14];
    u8 data[1];
} Packet;

typedef struct {
    char _p0[0x10];
    s32 f10;
} Clock;

extern Ctx *D_00167F38;
extern Clock *D_00167EFC;
extern s32 func_01EC9F18(const char *name, s32 a, s32 b);
extern s32 func_01EC9FE8(void);
extern Entry *func_01EC98E8(u32 arg0);
extern void *func_01EA0668(u32 arg0);
extern void func_01EA06A8(void *arg0);
extern void func_0011A9EC(void *, void *);
extern void *func_0011A370(void *, const void *, u32);
extern void func_01EC9B30(u32 a0, s32 a1);
extern void func_01EC9BA0(s32 a, s32 id, u32 code);

s32 func_01ECDF68__pal(Owner *o, s32 arg1, u32 len, Packet *pkt) {
    Entry *ent;
    s32 created;
    Layout *lay;
    s32 id;
    s32 total;
    s32 size;
    u8 *src;
    s32 i;
    Field *field;

    ent = 0;
    created = 0;
    if (o != D_00167F38->f138) {
        return -1;
    }
    if (len >= 0x100) {
        return -1;
    }
    if (o == 0) {
        return -1;
    }
    lay = &D_00167F38->f16C[pkt->f1];
    id = pkt->f8;
    if (pkt->f0 == o->f404 && D_00167F38->f17C[id] == 0) {
        ent = 0;
        if (func_01EC9F18(pkt->f14, (s32)o, pkt->f0) < 0) {
            id = func_01EC9FE8();
            if (id >= 0) {
                ent = func_01EC98E8(id);
            }
        } else {
            total = 0x24;
            for (i = 0; i < lay->f4; i++) {
                field = lay->f28[i];
                total += field->f4 * field->f8;
            }
            return total;
        }
    }
    if (D_00167F38->f17C[id] == 0) {
        ent = func_01EA0668(sizeof(Entry));
        if (ent == 0) {
            return 0x24;
        }
        ent->f4 = 2;
        ent->f10 = pkt->f0;
        ent->f34 = pkt->fC;
        ent->f38 = pkt->f10;
        ent->f3C = 0;
        ent->f24 = func_01EA0668(lay->f0);
        ent->f28 = func_01EA0668(lay->f0);
        ent->f40 = func_01EA0668(o->f460 * 4);
        ent->f44 = func_01EA0668(lay->f4 * 4);
        if (ent->f24 == 0 || ent->f28 == 0 || ent->f40 == 0 || ent->f44 == 0) {
            func_01EA06A8(&ent->f24);
            func_01EA06A8(&ent->f28);
            func_01EA06A8(&ent->f40);
            func_01EA06A8(&ent->f44);
            func_01EA06A8(&ent);
            return 0x24;
        }
        if (D_00167F38->f120 < id + 1) {
            D_00167F38->f120 = id + 1;
        }
        ent->f0 = id;
        created = 1;
        D_00167F38->f17C[id] = ent;
    } else {
        ent = func_01EC98E8(id);
    }
    if (ent == 0) {
        return 0x24;
    }
    ent->fC = pkt->f6;
    ent->f8 = pkt->f1;
    func_0011A9EC(ent->f14, pkt->f14);
    ent->f9 = pkt->f2;
    ent->fA = pkt->f4;
    ent->fB = pkt->f3;
    total = 0x24;
    src = (u8 *)pkt + total;
    for (i = 0; i < lay->f4; i++) {
        field = lay->f28[i];
        size = field->f4 * field->f8;
        if (ent != 0) {
            func_0011A370(ent->f24 + lay->f2C[i], src, size);
        }
        src += size;
        total += size;
        ent->f44[i] = D_00167EFC->f10;
    }
    func_0011A370(ent->f28, ent->f24, lay->f0);
    ent->f3C = D_00167EFC->f10;
    if (created) {
        func_01EC9B30(ent->f10, id);
    } else {
        func_01EC9BA0(ent->f10, id, -1);
    }
    return total;
}
