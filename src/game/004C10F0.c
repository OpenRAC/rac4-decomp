#include "common.h"

extern s32 func_0045E038(s32);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern s32 func_004BF098(s32 arg0);
extern s32 func_00504F68(u32 id, s32 enabled);
extern s32 func_00505238(s32 handle, u32 value);
extern s32 func_00505328(s32 handle, u32 value);
extern void *func_0054A980(s32 arg0);
extern s32 func_0054AAD8(s32 arg0);

typedef struct {
    u8 f0[4];
    s32 f4;
    s32 f8;
} TypeItem;

typedef struct {
    s32 f0;
    s32 f4;
    TypeItem *f8;
} TypeEntry;

typedef struct {
    u8 f0[0x54];
    s32 f54;
} TypeList;

// Update widget label, icon visibility, and text color for a list entry.
void func_004C10F0(TypeList *arg0, TypeEntry *arg1, s32 arg2) {
    TypeItem *item;

    item = arg1->f8;
    if (item->f8 == 0) {
        s32 *info = (s32 *)func_0054A980(func_0054AAD8(item->f4));
        func_00505238(func_004A1A60(&arg1->f4, 3), func_0045E038(info[1]));
    } else {
        s32 id = func_004BF098(item->f4);
        func_00505238(func_004A1A60(&arg1->f4, 3), func_0045E038(id));
    }
    if (item->f0[0] != 0) {
        goto show;
    }
    if (item->f0[1] != 0) {
        goto show;
    }
    if (item->f0[2] != 0) {
show:
        func_00504F68(func_004A1A60(&arg1->f4, 2), 1);
    } else {
        func_00504F68(func_004A1A60(&arg1->f4, 2), 0);
    }
    if (arg2 == arg0->f54) {
        func_00505328(func_004A1A60(&arg1->f4, 3), 0x80D0D0D0);
    } else {
        func_00505328(func_004A1A60(&arg1->f4, 3), 0x80808080);
    }
}
