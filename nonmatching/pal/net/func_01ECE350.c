/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 564 / disc 568.
 *
 * Best completed candidate p2.c, SIZE 564/568. The adjacent exact EE296 profile with
 * explicitly guarded do/while loops recovers the loop shape more closely than straight while
 * loops. The initial accumulated length is hoisted in front of saved-register stores. PAL
 * keeps the loop index as a stack word and gives different temporary order. The packet body
 * has no local packet-span checks beyond listed field tests. A future candidate needs evidence
 * for the dispatcher supplies and buffer extents as well as consistent Node/TransferGroup
 * field layouts. No relocation audit for the near. p3.c is raw-byte identical to p2.c despite
 * moving the count reset and changing the accumulator to signed.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01ECE350 nonmatching/pal/net/func_01ECE350.c --diff
 */
#include "net_transfer_record.h"

typedef struct {
    u8 pad00[4];
    u32 count;
    u32 size;
} TransferElement;

typedef struct {
    u8 pad00[4];
    s32 count;
    u8 pad08[0x20];
    TransferElement **elements;
    u32 *offsets;
} TransferGroup;

typedef struct {
    u8 pad00[0x100];
    u32 count;
    u8 pad104[0x68];
    TransferGroup *groups;
} TransferDirectory;

typedef struct {
    u8 pad00[8];
    u8 group;
    u8 pad09[3];
    s32 sender;
    u8 pad10[0x14];
    u8 *first;
    u8 *second;
    u8 pad2C[0x18];
    u32 *timestamps;
} TransferNode;

typedef struct {
    u8 group;
    u8 count;
    u16 id;
    u8 data[0];
} TransferBatch;

extern s32 *D_00167EFC;
extern s32 func_01EC98E8(u32);
extern void func_01EC9BA0(s32, s32, u32);
extern void *func_0011A370(void *, const void *, u32);

s32 func_01ECE350(void *context, s32 flags, u32 groupIndex, TransferBatch *message)
{
    u32 i = 0;
    u8 *cursor;
    TransferDirectory *directory;
    TransferGroup *group;
    TransferNode *node;
    u32 used = 4;
    if (groupIndex >= 0x100)
        return -1;
    directory = (TransferDirectory *)D_00167F38;
    if (message->id >= directory->count)
        return -1;
    group = &directory->groups[message->group];
    if (group == NULL)
        return -1;
    cursor = message->data;
    node = (TransferNode *)func_01EC98E8(message->id);
    if (node == NULL) {
        u32 count = message->count;
        if (count == 0)
            return used;
        do {
            s32 index = *cursor++;
            TransferElement *element;
            u32 size;
            if (index >= group->count)
                return -1;
            element = group->elements[index];
            if (element == NULL)
                return -1;
            used++;
            i++;
            size = element->count * element->size;
            used += size;
            cursor += size;
        } while (i < count);
        return used;
    }
    if (node->group != message->group)
        return -1;
    i = 0;
    if (message->count == 0)
        return used;
    do {
        s32 index = *cursor++;
        TransferElement *element;
        u32 size;
        u32 offset;
        u8 *dst;
        if (index >= group->count)
            return -1;
        element = group->elements[index];
        if (element == NULL)
            return -1;
        used++;
        i++;
        offset = group->offsets[index];
        dst = node->second + offset;
        func_0011A370(node->first + offset, cursor, element->count * element->size);
        func_0011A370(dst, cursor, element->count * element->size);
        size = element->count * element->size;
        node->timestamps[index] = D_00167EFC[4];
        used += size;
        cursor += size;
        func_01EC9BA0(node->sender, message->id, index);
    } while (i < message->count);
    return used;
}
