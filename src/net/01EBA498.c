/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u8 pad[2]; u8 idx; u8 pad3; } Head;
typedef struct { u8 pad[0x50]; } Rec;
typedef struct {
    Rec **f0;
    u8 pad4[0xC];
    s32 f10;
    u8 pad14[4];
} Entry;
typedef struct {
    u8 pad0[0x184];
    Rec *f184;
    Entry *f188;
    u8 pad18C[0x10];
    u16 f19C;
    u8 pad19E[6];
    u16 f1A4;
} Type1;

extern u16 func_01EB8E98(s32 arg0, s32 arg1);
extern s32 func_01EBC2E8(Type1 *, Entry *, s32);
extern s32 func_01EBAE58(Type1 *, void *, s32, IovList *);

/* Gives a table slot its record, counts it in the entry the head names, and tells the other side about it. Returns 0 or the error. */
s32 func_01EBA498(Type1 *obj, u16 slot, Head *head)
{
    Head h;
    struct { u16 f0; u8 f2; u8 f3; } msg;
    IovList l;
    /* FAKEMATCH: the first value is never read. It puts the first mention of e in front of the block that sets it, so
     * cse takes e for its uses there and gcse joins the two addresses by a copy (daddu $t0, $v0), as on the disc. */
    Entry *e = NULL;
    Rec **table;
    Rec *record;
    s32 r;
    u16 n;

    if (obj == NULL) {
        return 2;
    }
    n = obj->f1A4;
    if (n >= obj->f19C) {
        return 0;
    }
    h = *head;
    if (obj->f188 != NULL) {
        table = obj->f188[h.idx].f0;
        if (table[n] != NULL) {
            e = &obj->f188[h.idx];
            record = &obj->f184[slot];
            e->f0[slot] = record;
            e->f10++;
            r = func_01EBC2E8(obj, e, n);
            if (r != 0) {
                return r;
            }
            msg.f0 = func_01EB8E98(7, 4);
            msg.f2 = h.idx;
            l.count = 0;
            l.total = 0;
            l.v[l.count].p = &msg;
            l.v[l.count].n = 4;
            l.total += 4;
            l.count++;
            r = func_01EBAE58(obj, &obj->f184[slot], 0xF000, &l);
            if (r != 0) {
                return r;
            }
        }
    }
    return 0;
}
