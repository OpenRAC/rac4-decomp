#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    vu0_q f30;
    u8 pad40[0x24];
    f32 f64[3];
    void *f70;
    u8 pad74[4];
    f32 f78;
    u8 pad7C;
    u8 f7D;
    s16 f7E;
    u8 pad80[4];
    s16 f84;
    u8 pad86[8];
    s16 f8E;
    u8 pad90[4];
    s32 f94;
    u8 pad98[0x18];
} Obj;

typedef struct {
    vu0_q f0;
    u8 pad10[0x40];
    Obj *f50;
    Obj *f54;
    u8 pad58[0x2B0 - 0x58];
    s16 f2B0;
    u8 pad2B2;
    u8 f2B3;
    u8 pad2B4[0x14];
    f32 f2C8;
    u8 pad2CC[0xC];
    f32 f2D8;
    u8 pad2DC[0x58];
    s32 f334;
    u8 pad338[0x464 - 0x338];
    s32 f464;
    s32 f468;
    u8 pad46C[4];
} Slot;

typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
} ClassEntry;

extern Slot D_00229D80[];
extern ClassEntry *D_00221210__pal;
extern u8 D_00234010[];
extern void func_00453FE8(void *, void *, s32);
extern void func_0043A988(void *arg0);
extern void func_0043A9D0__pal(s32 arg0);
extern void func_004F8708(s32 arg0);

static inline void set_speed(Slot *slot, s32 idx, Obj *obj)
{
    f32 speed = obj->f78;

    slot->f2B3 = 0;
    if (speed > 0.0f) {
        D_00229D80[idx].f2D8 = speed;
        D_00229D80[idx].f2C8 = speed;
    } else {
        D_00229D80[idx].f2D8 = 0.018f;
        D_00229D80[idx].f2C8 = 0.018f;
    }
}

/* Makes obj the current object of slot D_00229D80[obj->f94]: sets speed or f2B0 or copies the old transform by mode, copies its 0x280-byte D_00234010 block, links both objects and stores the position */
void func_0043AFC8(Obj *obj, s32 arg1)
{
    s32 idx = obj->f94;
    s32 i = idx;
    Slot *slot = &D_00229D80[idx];
    Obj *cur = slot->f50;
    s32 state = cur->f7E;
    u8 *info;
    s32 kind;
    s32 off;
    u8 *dst;
    u8 *src;

    if (arg1 != 0 || slot->f468 > 0)
        state = 4;
    info = D_00221210__pal[obj->f84].f1C;
    kind = 0;
    if (info != 0)
        kind = info[0x1D];

    if (state == 4) {
        slot->f2B0 = 0;
        obj->f8E = 1;
    } else if (state == 2 || kind == 1 || kind == 5) {
        if (kind == 1) {
            set_speed(slot, i, obj);
        } else if (kind == 5) {
            f32 speed = obj->f78;

            slot->f2B3 = 2;
            if (speed > 0.0f)
                D_00229D80[i].f334 = speed;
            else
                D_00229D80[i].f334 = 40;
        }
        if (slot->f2B0 == 0)
            slot->f2B0 = 1;
        else
            slot->f2B0 = 2;
    } else if (cur->f7E == 3 || cur->f7E == 5 || kind == 3 || kind == 6) {
        obj->f30 = cur->f30;
        obj->f0 = cur->f0;
        obj->f10 = cur->f10;
        obj->f20 = cur->f20;
        obj->f7D = 2;
        if (cur->f7E == 5 || kind == 6)
            set_speed(slot, i, obj);
    } else {
        obj->f8E = 1;
    }

    off = i * 0x780;
    cur->f7E = 0;
    cur->f7D = 0;
    cur->f8E = 0;
    slot->f54 = cur;
    dst = off + (D_00234010 - 0x280);
    src = off + (D_00234010 - 0x500);
    func_00453FE8(dst, src, 0x280);
    slot->f54->f70 = dst;
    slot->f50 = obj;
    obj->f70 = src;
    slot->f464 = 0;
    cur = obj;
    func_0043A988(cur);
    func_0043A9D0__pal(idx);
    slot->f0 = cur->f30;
    vec_unpack(cur->f64, cur->f30);
    func_004F8708(idx);
}
