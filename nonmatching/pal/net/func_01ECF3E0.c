/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 81/356 (34 words differ).
 *
 * The first guard, saved-register schedule and final stores before group emission differ.
 * The completion callback receives a two-word record. The PAL call prepares a1 for 01EA3B10 while the existing mapped source declares one input. Resolve that inherited interface discrepancy before landing.
 * 6/8 checked references match at their offsets. 2/2 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01ECF3E0 nonmatching/pal/net/func_01ECF3E0.c --diff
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
    u16 first;
    u16 second;
} GroupUpdate;

extern s32 func_01ECCB50(Group *group);
extern void func_01EA0368(Group *group, s32 index);
extern s32 func_01ECC958(void *group, s32 index);
extern s32 func_01EA3B10(u8 *group, s32 mode);
extern void func_01ECCCD8(s32 group, s32 index);

/* Apply the pending group update and notify the completion handler. */
s32 func_01ECF3E0(Group *group, s32 reason, u32 index, const GroupUpdate *update)
{
    GroupControl **control = &D_00167FB8;
    GroupRecord *record;
    GroupPeer *peer;
    u32 active;

    if (group == NULL || index >= 0x100)
        return -1;
    if ((*control)->f124 != 0)
        return 4;
    active = group->activeIndex;
    if (active == 0x100)
        return -1;
    record = (GroupRecord *)func_01EC8EA8((s32)group, active);
    if (record == NULL)
        return -1;
    if ((*control)->f13C == 1) {
        NetCompletion completion;
        func_01ECCB50(group);
        if ((*control)->f140 != NULL) {
            completion.code = 7;
            completion.argument = (*control)->f144;
            (*control)->f140(&completion);
            (*control)->f144 = 0;
            (*control)->f140 = NULL;
        }
    } else {
        peer = group->active;
        if (peer == NULL)
            return -1;
        peer->state = 4;
        func_01EA0368(group, -1);
        func_01ECC958(group, index);
        (*control)->f124 = 1;
        record->f10 = update->second;
        record->f00 = D_00167F7C->f10;
        record->f08 = update->first;
        func_01EA3B10((u8 *)group, 1);
        func_01ECCCD8((s32)group, active);
    }
    return 4;
}
