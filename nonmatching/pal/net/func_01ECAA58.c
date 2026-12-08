/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. SIZE ours 508 / disc 520.
 *
 * The first input spill, allocation guards and final stores differ in placement.
 * The ninth argument arrives on the stack. The transfer entry shares the 0x44-byte stride of the mapped lookup, and its pointer-word arithmetic assumes successful allocation within the target address range.
 * 0/6 checked references match at their offsets. 6/6 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01ECAA58 nonmatching/pal/net/func_01ECAA58.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0xC];
    s32 state;
    s32 f10;
    s32 f14;
    u8 pad18[4];
    s32 f1C;
    s32 f20;
} GroupPeer;

typedef struct {
    GroupPeer *peers[0x100];
    GroupPeer *active;
    u32 activeIndex;
    u8 pad408[0x54];
    s32 f45C;
} Group;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    u32 f14;
} GroupRecord;

typedef struct {
    u8 state;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 pad06[2];
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s16 f24;
    s16 f26;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
} TransferRecord;

typedef struct {
    s32 code;
    s32 argument;
} NetCompletion;

typedef void (*TransferCallback)(s32 group, u32 index, const u8 *data, u32 size);

typedef struct {
    u8 pad00[0x124];
    s32 f124;
    u8 pad128[0x14];
    s32 f13C;
    void (*f140)(NetCompletion *completion);
    s32 f144;
    u8 pad148[0x28];
    TransferCallback f170[0];
} GroupControl;

typedef struct {
    u8 pad00[0x10];
    s32 f10;
} NetClock;

extern GroupControl *D_00167FB8;
extern NetClock *D_00167F7C;
extern s32 func_01EC8EA8(s32 group, u32 index);
extern s32 func_01EA0668(u32 size);
extern void func_01EA06A8(s32 *address);
extern TransferRecord *func_01EC9A28(u32 index);

typedef struct {
    u8 pad00[0x11C];
    u32 limit;
    u8 pad120[0x18];
    Group *group;
} GroupStorage;

extern GroupStorage D_001B72D8;
extern s32 func_01EA6C60(s32 *queue, s32 size, s32 address);

/* Find an available transfer record and allocate its storage. */
s32 func_01ECAA58(s32 *out, s32 size, s32 value, u32 scope, s32 type, s32 target, s32 tag, s32 first, s32 last)
{
    Group *group;
    GroupRecord *range;
    TransferRecord *entry;
    u32 i;
    s32 index;

    if (out == NULL)
        return 0x17;
    *out = -1;
    if (size < 0 || value < 0)
        return 0x17;
    group = D_001B72D8.group;
    if (group == NULL)
        return 0xF;
    if (scope >= D_001B72D8.limit)
        return 0x17;
    if (group->activeIndex == 0x100)
        return 0x15;
    range = (GroupRecord *)func_01EC8EA8((s32)group, group->activeIndex);
    if (range == NULL)
        return 0x15;
    for (i = 0; i < range->f14; ++i) {
        index = range->f10 + i;
        entry = func_01EC9A28(index);
        if (entry == NULL)
            break;
        if (entry->state != 2) {
            entry->f10 = func_01EA0668(size);
            if (entry->f10 == 0) {
                entry->state = 0;
                return 0x16;
            }
            if (func_01EA6C60(&entry->f2C, size, entry->f10) != 0) {
                func_01EA06A8(&entry->f10);
                break;
            }
            entry->state = 2;
            entry->f24 = first;
            entry->f0C = group->activeIndex;
            entry->f20 = value;
            entry->f03 = scope;
            entry->f02 = type;
            entry->f18 = entry->f10;
            entry->f26 = last;
            entry->f14 = entry->f10 + size;
            entry->f01 = tag;
            entry->f04 = 0;
            entry->f08 = target;
            entry->f28 = 0;
            entry->f1C = 0;
            entry->f05 = target == -1;
            *out = index;
            return 0;
        }
    }
    return 0x14;
}
