#include "common.h"

typedef struct Object Object;
typedef struct ObjectVtable {
    void *unused[2];
    void (*destroy)(Object *, s32);
    void *fC;
    void *f10;
    s32 (*supports)(Object *, u32);
} ObjectVtable;
struct Object {
    s32 f0, f4;
    ObjectVtable *vtable;
};
typedef struct Allocator Allocator;
typedef struct AllocatorVtable {
    void *unused[3];
    void (*release)(Allocator *, void *);
} AllocatorVtable;
struct Allocator {
    AllocatorVtable *vtable;
};
typedef struct Manager {
    void *f0;
    u8 *state;
} Manager;
typedef struct HashEntry {
    u32 key;
    void *value;
} HashEntry;
typedef struct Table {
    s32 f0, f4;
    HashEntry entries[1024];
} Table;
typedef struct Owner {
    u8 unk0[0x3C];
    void **blocks;
} Owner;
typedef struct Context {
    u8 unk0[0x1CC];
    Table table;
} Context;

extern Manager D_00222138[];
extern u8 D_00222210;
extern u32 D_00220BEC;
extern s32 func_004FF940(s32 arg0);
extern void *func_00500C20(Table *table, u32 key);
extern void *func_00500AA0(void *arg0);
extern void func_00504CC8(void **blocks, u32 flags);
extern void *func_005010E0(void);
extern s32 func_005011A8(void *arg0, s32 arg1);

static inline Manager *get_manager(void)
{
    Manager *manager = D_00222138;
    if (manager->state)
        return manager;
    return func_005010E0();
}

static inline u8 is_free(Table *table, s32 index)
{
    void *value = table->entries[index].value;
    s32 is_tombstone = value == &D_00222210;

    if (value == 0)
        return 1;
    return is_tombstone;
}

static inline void *value_at(Table *table, s32 index)
{
    if (is_free(table, index) || index >= 0x400)
        return 0;
    return table->entries[index].value;
}

static inline u32 key_at(Table *table, s32 index)
{
    if (is_free(table, index) || index >= 0x400)
        return 0;
    return table->entries[index].key;
}

/* Removes the object stored at index of the context's table and releases it. */
s32 func_00501698(s32 context, s32 index)
{
    Context *c = (Context *)func_004FF940(context);
    Object *obj;
    Owner *owner;
    void **blocks;
    s32 kept;
    Allocator *allocator;
    u32 key;

    obj = value_at(&c->table, index);
    if (obj && !obj->f0) {
        key = key_at(&c->table, index);
        func_00500C20(&c->table, key);
        owner = func_00500AA0(obj);
        if (owner) {
            blocks = owner->blocks;
            if (blocks) {
                func_00504CC8(blocks, 2);
                allocator = (Allocator *)func_005011A8(get_manager(), 2);
                allocator->vtable->release(allocator, blocks);
            }
        }
        kept = obj->vtable->supports(obj, D_00220BEC);
        obj->vtable->destroy(obj, 2);
        if (kept) {
            allocator = (Allocator *)func_005011A8(get_manager(), 4);
            allocator->vtable->release(allocator, obj);
        } else {
            allocator = (Allocator *)func_005011A8(get_manager(), 1);
            allocator->vtable->release(allocator, obj);
        }
        return 1;
    }
    return 0;
}
