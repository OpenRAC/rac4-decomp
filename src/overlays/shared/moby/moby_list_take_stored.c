#include "common.h"
#include "names/levels.h"

typedef struct MobyClass {
    char _p0[0x10];
    s32 collision;
    char _p14[0x44 - 0x14];
    u16 moby_flags;
} MobyClass;

typedef struct StoredMobyList {
    char _p0[0x4];
    void (*on_take)(void *);
    struct StoredMobyList *head;
    s32 fC;
    char _p10[0x24 - 0x10];
    MobyClass *class_data;
    char _p28[0x34 - 0x28];
    u16 mode_flags;
    char _p36[0x98 - 0x36];
    s32 collision;
    char _p9C[0xB8 - 0x9C];
    struct StoredMobyList *next_stored;
} StoredMobyList;

extern void *func_L00_005DEBD0(s32, s32, s32);

/* Takes a node off the list in slot 0xF, runs its callback or copies the item's flags, and returns it. */
void *moby_list_take_stored(s32 arg0) {
    StoredMobyList *node;
    StoredMobyList *obj;
    MobyClass *item;
    s32 flags;
    s32 val;

    node = func_L00_005DEBD0(arg0, 0xF, 0x10);
    if (node == 0) {
        return 0;
    }
    obj = node->head;
    if (obj == 0) {
        return 0;
    }
    node->head = obj->next_stored;
    obj->next_stored = 0;
    if (node->head == 0) {
        node->fC = 0;
    }
    if (node->on_take != 0) {
        node->on_take(obj);
    } else {
        item = obj->class_data;
        flags = obj->mode_flags & 0xFFBE;
        obj->mode_flags = flags;
        flags = flags | (item->moby_flags & 0x1000);
        obj->mode_flags = flags;
        flags = flags & 0xFFFD;
        val = item->collision;
        obj->mode_flags = flags;
        obj->collision = val;
    }
    return obj;
}
