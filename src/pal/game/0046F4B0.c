#include "common.h"

typedef struct {
    s16 base;
    s16 length;
    u8 pad4[4];
} Block;

typedef struct {
    u8 pad0[6];
    u8 first;
    u8 count;
} Range;

typedef struct {
    u8 pad0[0x1C];
    Range *range;
} Model;

typedef struct Part {
    Model *model;
    f32 frame;
    u8 pad8[6];
    s16 block;
    struct Part *next;
    u8 pad14;
    u8 flags;
    u8 slot0;
    u8 slot1;
    f32 blend;
} Part;

typedef struct {
    u8 pad0[8];
    u8 count;
    u8 pad9[0xF];
    void *data;
    s32 *table;
} Resource;

typedef struct {
    u8 pad0[0x24];
    Resource *resource;
    u8 pad28[0x18];
    void *descriptor;
    f32 frame;
    u8 pad48[6];
    s16 block;
    Part *parts;
    u8 pad54;
    u8 flags;
    u8 pad56[6];
    void *extra;
} Object;

extern Block D_0026B0C0[];
extern u8 D_002670C0[];
extern void func_0046A080(const void *, s32, s32);
extern void func_0046A0C0(void);
extern void func_0046E3D8(s32);
extern void func_0046F180(void *, s32);
extern void func_0046F2C8(const void *, f32);
extern void func_0046E460(s32, s32, s32, s32);
extern void func_0046F188(void *, s32, f32);
extern void func_0046F3A8(u8 *, f32, f32);
extern void func_0046F710(void *);
extern void func_0046A100(s32, s32, s32);
extern void func_0046A140(void);

void func_0046F4B0(Object *object, s32 target)
{
    Resource *resource = object->resource;
    Part *part;
    Block *block;
    Range *range;

    if (resource->count == 0)
        return;
    func_0046A080(resource->data, resource->count, 0x2000);
    func_0046A0C0();
    func_0046E3D8(resource->count);
    if (object->flags & 4) {
        Block *head = &D_0026B0C0[object->block];

        func_0046F180(D_002670C0 + head->base * 32, head->length);
    } else {
        func_0046F2C8(object->descriptor, object->frame);
    }
    for (part = object->parts; part != 0; part = part->next) {
        range = part->model->range;
        if (part->slot0 == 0xFF) {
            func_0046E460(range->first, range->count, 0, 0);
        } else if (part->slot1 == 0xFF) {
            func_0046E460(range->first, range->count, resource->table[part->slot0 + 1], 0);
        } else {
            func_0046E460(range->first, range->count, resource->table[part->slot0 + 1],
                          resource->table[part->slot1 + 1]);
        }
        if (part->flags & 4) {
            block = &D_0026B0C0[part->block];
            func_0046F188(D_002670C0 + block->base * 32, block->length, part->blend);
        } else {
            func_0046F3A8((u8 *)part->model, part->frame, part->blend);
        }
    }
    if (object->extra != 0)
        func_0046F710(object->extra);
    if (target != 0x70000000) {
        func_0046A100(target, resource->count * 4, 0);
        func_0046A140();
    }
}
