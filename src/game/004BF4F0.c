#include "common.h"

extern s32 func_004BFA60(u32 kind);
extern s32 func_004C0CD0(s32 arg0);
extern s32 func_004C0DD0(s32 arg0);
extern s32 func_004C0E80(u32 arg0);
extern s32 func_004C0F78(u32 value);
extern s32 func_00505B20(void);

extern s32 D_0021DE10;
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern s32 D_0021F198;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} TypeItem;

typedef struct {
    s32 f0;
    s32 f4;
    TypeItem *f8;
    u8 fC[0xC];
} TypeEntry;

typedef struct {
    u8 f0[0x34];
    TypeEntry *f34;
    u8 f38[0x18];
    s32 f50;
    s32 f54;
} TypeList;

typedef struct {
    u8 f0[0x1EC];
    TypeList f1EC;
    u8 f244[0x14];
} TypeObj;

extern TypeObj D_30B358[];

static inline s32 get_count(TypeList *list) {
    return list->f50;
}

static inline TypeEntry *get_entry(TypeList *list, s32 idx) {
    if (idx < 0) {
        idx = list->f54;
    }
    if (idx < 0) {
        return NULL;
    }
    return &list->f34[idx];
}

// Find matching entry index in the current object's list when an upgrade is available.
s32 func_004BF4F0(void) {
    s32 result = -1;
    s32 first = 1;
    TypeObj *obj;
    s32 kind;
    s32 cond;
    s32 i;

    obj = &D_30B358[func_00505B20()];
    kind = func_004BFA60(D_0021F198);
    if (kind == -1) {
        cond = func_004C0DD0(D_0021DE10) > func_004C0CD0(D_0021DE10);
    } else {
        cond = func_004C0F78(kind) > func_004C0E80(kind);
    }
    if (cond) {
        for (i = 0; i < get_count(&obj->f1EC); i++) {
            TypeItem *item = get_entry(&obj->f1EC, i)->f8;
            if (item->f8 == 0) {
                s32 val = item->f4;
                if (D_0021EDD4 == 0 && D_0021EDD8 == 1) {
                    val += 0x14;
                }
                if (val == D_0021DE10) {
                    result = i;
                }
            } else if (item->f4 == kind && first) {
                result = i;
                first = 0;
            }
        }
    }
    return result;
}
