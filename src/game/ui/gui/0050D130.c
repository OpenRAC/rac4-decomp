#include "common.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    s32 f10;
    s32 f14;
} Type1;

typedef struct {
    s32 f0[6];
    void (*f18)(void *, void *, void *);
} Type2;

typedef struct {
    s32 f0[6];
    void (*f18)(void *, void *);
} Type3;

typedef struct {
    s32 f0;
    s32 f4;
    Type2 *f8;
} Type4;

typedef struct {
    s32 f0;
    s32 f4;
    Type3 *f8;
    u32 fC;
} Type5;

typedef struct {
    u8 f0[0x40];
    Type5 *f40[0x69];
    Type4 *f1E4;
    s32 f1E8;
    s32 f1EC;
    f32 f1F0;
    f32 f1F4;
    f32 f1F8;
    f32 f1FC;
} Type6;

/* Computes a group's content rectangle inside the given rectangle and hands it to the custom
   layout object, or else passes the given rectangle to every visible child. Returns 1. */
s32 func_0050D130(Type6 *group, Type1 *rect) {
    Type1 content;
    f32 width;
    f32 height;
    s32 i;

    width = rect->f8 - rect->f0;
    height = rect->fC - rect->f4;
    content = *rect;
    content.f0 = width * group->f1F0 + rect->f0;
    content.f4 = height * group->f1F4 + rect->f4;
    content.f8 = width * group->f1F8 + rect->f0;
    content.fC = height * group->f1FC + rect->f4;

    if (group->f1E4 != NULL) {
        group->f1E4->f8->f18(group->f1E4, &content, group->f40);
    } else {
        for (i = 0; i < group->f1E8; i++) {
            Type5 *item = group->f40[i];
            if (item->fC & 1) {
                if (!(item->fC & 0x10000)) {
                    item->f8->f18(item, rect);
                }
            }
        }
    }

    return 1;
}
