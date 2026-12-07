#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Slot {
    u8 pad[0x200];
    u8 data[0x30];
    u128 q230;
    u8 pad2[0x2B0 - 0x240];
    s16 h2B0;
    u8 pad3[0x2D0 - 0x2B2];
    f32 f2D0;
} Slot;

typedef struct Obj {
    u8 pad[0x30];
    u128 q30;
    u8 pad2[0x94 - 0x40];
    s32 f94;
} Obj;

typedef struct Record {
    u8 pad[0x25CC];
    s32 i25CC;
    u8 pad2[0x2662 - 0x25D0];
    u8 b2662;
    u8 pad3[0x2ECE - 0x2663];
    u8 b2ECE;
    u8 pad4[0x2ED0 - 0x2ECF];
    u8 b2ED0;
} Record;

extern u8 D_0022CA80[];
extern s32 D_0021E6B4;

extern void *func_006A9160(s32);
extern void func_L00_005BCBF0(void *, void *, s32);

void func_L00_005909B8(Obj *obj) {
    Slot *s = (Slot *)(obj->f94 * 0x470 + D_0022CA80);
    obj->q30 = s->q230;
    func_L00_005BCBF0(obj, s->data, 0x30);
    if (s->h2B0 == 3 && s->f2D0 >= 0.5f) {
        func_006A9160(obj->f94);
        if (((Record *)func_006A9160(obj->f94))->b2662 != 0) {
            s->f2D0 = 1.0f;
        } else {
            Record *q = (Record *)func_006A9160(obj->f94);
            if (q) q->b2662 = 1;
        }
    } else if (D_0021E6B4 == 1) {
        Record *p = (Record *)func_006A9160(obj->f94);
        if (s->h2B0 == 0 && p) {
            s32 ok = 0;
            if (p->i25CC == 1 || p->i25CC == 0x1D || p->b2ECE != 0 || p->b2ED0 != 0) ok = 1;
            if ((u8)ok) {
                Record *q = (Record *)func_006A9160(obj->f94);
                if (q) q->b2662 = 1;
            }
        }
    } else if (s->h2B0 == 0) {
        Record *q = (Record *)func_006A9160(obj->f94);
        if (q) q->b2662 = 1;
    }
}
