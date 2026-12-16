#include "common.h"

typedef struct {
    s32 w[0x23];
} Blk8C;

typedef struct {
    u8 pad0[0x1C];
    s32 id;
    u8 pos[0x20];
    Blk8C info;
} Item;

typedef struct {
    void *s[2];
} Pair;

typedef struct {
    s32 pad0;
    s32 count;
    Item **items;
} Entry;

typedef struct {
    u8 on;
    u8 pad1[3];
    s32 index;
    u8 pad8[8];
    s32 id;
    u8 pad14[0x14];
    Entry entries[1];
} Table;

typedef struct {
    u8 pad0[0xE0];
    u8 *obj;
    u8 padE4[0x240 - 0xE4];
    s32 flags;
    u8 pad244[0x6E0 - 0x244];
    s32 id;
    s32 count;
    s32 ids[64];
    Blk8C infos[64];
} Menu;

extern u8 *D_002233A4;
extern char D_00221300[];
f32 D_00221318 = 0.28f;
extern s32 func_L00_005C9F50(s32);
extern u8 *func_L00_0069D9B8(u32);
extern void func_L00_00764F88(void *, void *, s32, f32, f32, f32);

#define VCALL(obj, off) (*(void **)(*(u8 **)((u8 *)(obj) + 0x58) + (off)))

void func_L00_0074BE68(Menu *arg0) {
    u8 items[64][16];
    void *ptrs[64];
    Table *t;
    Entry *e;
    Item *it;
    u8 *info;
    f32 scale;
    s32 *ids;
    void **out;
    s32 n;
    s32 i;
    s32 count;
    s32 sel;
    s32 cur;
    s32 r;

    t = *(Table **)(D_002233A4 + 0x38);
    e = NULL;
    if (t->on != 0 && t->index >= 0) {
        e = &t->entries[t->index];
    }
    if (e == NULL) {
        return;
    }
    if (t->id == arg0->id) {
        return;
    }
    arg0->id = t->id;
    n = e->count;
    arg0->count = n;
    if (n > 64) {
        arg0->count = 64;
    }
    cur = -1;
    r = ((s32 (*)(u8 *))VCALL(arg0->obj, 0xA8))(arg0->obj);
    if (r != -1) {
        cur = arg0->ids[r];
    }
    count = 0;
    sel = 0;
    for (i = 0; i < arg0->count; i++) {
        out = ptrs;
        ids = arg0->ids;
        it = e->items[i];
        if (it->info.w[0] != 0) {
            scale = 1.0f;
            info = func_L00_0069D9B8(arg0->flags | 0x30);
            if (info != NULL) {
                scale = *(f32 *)(info + 0x1C);
            }
            func_L00_00764F88(items[count], it->pos, 0, scale, D_00221318, 1.0f);
            *(void **)((u8 *)out + (count << 2)) = items[count];
            *(s32 *)((u8 *)ids + (count << 2)) = it->id;
            arg0->infos[count] = it->info;
            if (cur == it->id) {
                sel = count;
            }
            count++;
        }
    }
    arg0->count = count;
    if (count > 0) {
        ((void (*)(u8 *, s32, void **))VCALL(arg0->obj, 0x80))(arg0->obj, count, ptrs);
        ((void (*)(u8 *, s32))VCALL(arg0->obj, 0xA4))(arg0->obj, sel);
        ((s32 (*)(u8 *, s32, s32))VCALL(arg0->obj, 0x24))(arg0->obj, 2, 0);
    } else {
        Pair list = { { D_00221300, (void *)func_L00_005C9F50(0x101A) } };

        ((s32 (*)(u8 *, s32, s32))VCALL(arg0->obj, 0x24))(arg0->obj, 3, 0);
        ((void (*)(u8 *, s32, void **))VCALL(arg0->obj, 0x80))(arg0->obj, 2, list.s);
    }
}
