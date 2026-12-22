#include "common.h"
#include "vu0.h"

typedef union {
    vu0_q aligned[11];
    struct {
        u8 pad00[0x20];
        s16 classId;
        u8 pad22[2];
        s16 privateSize;
        u8 pad26[8];
        u8 type;
        u8 pad2F[0x18];
        u8 selector;
    } fields;
} Descriptor;

typedef struct {
    u8 pad00[6];
    u8 enabled;
    u8 pad07[0x24 - 7];
    f32 scale;
} Model;

typedef struct Object Object;

typedef struct {
    u8 pad00[0x64];
    Object *other;
    u8 primary;
} Pair;

struct Object {
    u8 pad00[0x24];
    Model *model;
    u8 pad28[9];
    u8 active;
    u16 opacity;
    u16 flags;
    u8 pad36[2];
    u64 data;
    u8 pad40[0x15];
    u8 state;
    u8 pad56[0xE];
    u8 low, high, detail, paired;
    u8 pad68[8];
    f32 scale;
    u8 pad74[0x1C];
    s32 owner;
    u8 pad94[0x14];
    void *update;
    Pair *pair;
    u8 padB0[8];
    Object *parent;
};

typedef struct {
    s32 id;
    u8 pad04[0x3EC - 4];
    f32 time;
    u8 pad3F0[0x22F0 - 0x3F0];
    Object *first, *second;
    u8 f22F8;
    u8 pad22F9[7];
    s32 flags, frame;
    u8 f2308;
    u8 pad2309[0xB];
    s32 mode, selected;
    u8 pad231C[0x24];
    Object *extra[2];
    u8 pad2348[0x1C];
    s32 f2364, f2368;
    u8 pad236C[0x24];
    Object *old;
    u8 pad2394[0x4C];
    Object *accessory;
    u8 pad23E4[0xCC];
    s32 fallback;
    u8 pad24B4[0x2665 - 0x24B4];
    u8 f2665;
    u8 pad2666[7];
    u8 local;
    u8 pad266E[3];
    u8 type;
    u8 pad2672[2];
    s32 required;
    u8 pad2678[0x14];
    s32 request;
    u8 pad2690[0x54];
    u8 *equipment;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Object *parent;
} Owner;

extern s32 D_L00_0022218C;
extern s32 *D_0021DDA4;
extern s32 D_0021DDB8;
extern s32 D_0021E6B4;
extern Descriptor *func_00548D28(s32, s32);
extern Object *func_0046B930(s32, s32);
extern s16 func_00547D58(void *, s32);
extern void func_00549840(Object *, s32, s32);
extern s32 func_L00_006FFE50(u8 *, s32);
extern f32 func_00548580(s32);
extern s32 func_00547EC8(u8 *, s32);
extern void func_00473868(void *, s32, s32, f32);
extern void func_0046BDD0(void *);
extern s32 func_L00_006BEC80(s32, Object *);

static inline void set_detail(Owner *p, Object *obj)
{
    if (!p->local || *D_0021DDA4 >= 2) {
        obj->low = 0;
        obj->high = 10;
    } else {
        obj->low = 10;
        obj->high = 32;
    }
    if (obj->model && obj->model->enabled) obj->detail = 16;
}

static inline void setup(Owner *p, Object *obj, s32 id, Descriptor *desc, s32 secondary)
{
    s32 elapsed;
    f32 remaining;

    obj->opacity = 255;
    obj->active = 1;
    obj->data = p->parent->data;
    obj->parent = p->parent;
    if (secondary) obj->flags |= 0x8000;
    obj->scale = obj->model->scale * 1.2f;
    obj->state |= 0x10;
    func_00549840(obj, desc->fields.selector, func_00547D58(p->equipment, desc->fields.selector));
    set_detail(p, obj);
    if (secondary) p->second = obj;
    else p->first = obj;
    p->f2308 = 0;
    p->mode = 2;
    elapsed = D_0021DDB8 - func_L00_006FFE50(p->equipment, id);
    if (elapsed >= 0) {
        if (elapsed > (s32)(func_00548580(id) * 60.0f)) {
            p->time = 0.0f;
        } else {
            remaining = ((s32)(func_00548580(id) * 60.0f) - elapsed) * (1.0f / 60.0f);
            if (remaining == 1275627648.0f) p->time = 0.0f;
            else p->time = remaining;
        }
    }
    p->f2665 = 0;
    if (secondary) p->f22F8 = 0;
    if (func_00547EC8(p->equipment, id) && !func_00547EC8(p->equipment, id))
        p->f2308 = 255;
    if (id == 1) {
        obj->owner = p->id;
        p->flags = 0x80;
        p->mode = 2;
        obj->state &= ~0x10;
        func_00473868(obj, 1, 1, 0.0f);
    } else if (D_0021E6B4 != 1) {
        p->flags = 0x20;
    } else if (!secondary) {
        p->flags = 0;
    }
    p->type = func_00548D28(p->selected, 0)->fields.type;
}

/* Instantiate the selected model, its optional pair and the accessory objects. */
void func_L00_006B9010(void *owner)
{
    Owner *p = owner;
    Descriptor desc;
    Object *obj;
    Pair *pair;
    s32 id;

    if (!p->first && D_L00_0022218C > p->frame && (!p->required || p->required == p->request)) {
        id = p->request;
        if (!id) {
            id = 1;
            if (p->fallback) id = p->fallback;
        }
        func_00548D28(id, 0);
        p->selected = id;
        desc = *func_00548D28(id, 0);
        obj = func_0046B930(desc.fields.classId, desc.fields.privateSize);
        if (obj) setup(p, obj, id, &desc, 0);
        if (desc.fields.classId == 0x1094) {
            obj = func_0046B930(desc.fields.classId, desc.fields.privateSize);
            if (obj) {
                setup(p, obj, id, &desc, 1);
                pair = p->first->pair;
                pair->other = p->second;
                pair->primary = 1;
                pair = p->second->pair;
                pair->other = p->first;
                pair->primary = 0;
            }
            p->first->paired = 1;
        }
    }
    if (!p->accessory) {
        if (D_0021E6B4 != 1) {
            Object *obj = func_0046B930(0x246B, 0x80);
            if (obj) {
                obj->active = 1;
                obj->opacity = 32;
                obj->data = p->parent->data;
                if (obj->model && obj->model->enabled) obj->detail = 16;
                p->accessory = obj;
            }
        }
    } else {
        p->accessory->flags |= 0x80;
    }
    if (p->old) {
        func_0046BDD0(p->old);
        p->old = NULL;
    }
    {
        Object *current = NULL;

        if (p->mode == 2) current = p->first;
        if (func_L00_006BEC80((s32)p, current)) current->state |= 0x10;
    }
    p->f2368 = 17;
    if (!p->extra[0]) {
        Object *obj = func_0046B930(0x262D, 0x80);
        if (obj) {
            obj->opacity = 128;
            obj->active = 1;
            obj->data = p->parent->data;
            obj->flags |= 0x8000;
            obj->update = NULL;
            set_detail(p, obj);
            p->extra[0] = obj;
            p->f2364 = 2;
        }
        obj = func_0046B930(0x262D, 0x80);
        if (obj) {
            obj->opacity = 128;
            obj->active = 1;
            obj->data = p->parent->data;
            obj->update = NULL;
            set_detail(p, obj);
            p->extra[1] = obj;
            p->f2364 = 2;
        }
    }
}
