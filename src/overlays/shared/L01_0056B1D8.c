#include "common.h"
#include "vu0.h"

typedef struct Item Item;
struct Item {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    Item *f1C;
    void *f20;
    u32 f24;
    f32 f28;
    f32 f2C;
};
typedef struct Zone {
    u8 pad0[0x1A8];
    Item *f1A8;
    struct Zone *f1AC;
    u8 pad1B0[0x1BC - 0x1B0];
    f32 f1BC;
    f32 f1C0;
} Zone;
typedef struct Obj Obj;
struct Obj {
    u8 pad0[0x10];
    f32 f10;
    f32 f14;
    u8 pad18[0x28 - 0x18];
    Obj *f28;
    u8 pad2C[0xAC - 0x2C];
    Item *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
};
typedef struct {
    u8 pad0[0x3EC];
    Item *f3EC;
    Zone *f3F0;
    s32 f3F4;
} Owner;

extern struct { Obj *v; } D_00222D34;
struct { u16 n; } D_0021E92A = { 0xFFFF };
extern s32 func_00472518(void *, s32, s32);

/* Collects the matching objects into the owner's sorted lists, ordered by height within their zone. */
void func_L01_0056B1D8(Owner *owner)
{
    Obj *obj;
    s32 kind;

    if (owner == 0) {
        return;
    }
    owner->f3EC = 0;
    obj = D_00222D34.v;
    if (obj == 0) {
        return;
    }
    kind = 0x210C;
    do {
        if (obj->fBC == kind && func_00472518(&obj->f10, owner->f3F4, 0)) {
            Item *item = obj->fAC;
            Zone *zone;
            Zone *best;
            Item *prev;
            Item *next;
            s32 done;

                        if (item != 0) {
            item->f28 = vu0_load_f(&obj->f10);
            item->f2C = vu0_load_f(&obj->f14);
            best = 0;
            done = 0;
            for (zone = owner->f3F0; zone != 0 && !done; zone = zone->f1AC) {
                if (__builtin_fabsf(zone->f1BC - item->f28) < 1.0f && item->f2C < zone->f1C0) {
                    best = zone;
                    done = 1;
                }
            }
            prev = 0;
            next = best != 0 ? best->f1A8 : owner->f3EC;
            done = 0;
            while (!done) {
                if (next != 0 && item->f2C < next->f2C) {
                    prev = next;
                    next = next->f1C;
                } else {
                    done = 1;
                }
            }
            if (prev != 0) {
                prev->f1C = item;
            } else if (best != 0) {
                best->f1A8 = item;
            } else {
                owner->f3EC = item;
            }
            item->f1C = next;
            item->f14 = 0;
            item->f18 = 0;
            item->f20 = owner;
            item->f24 = ++D_0021E92A.n;
            }
        }
        obj = obj->f28;
    } while (obj != 0);
}
