#ifndef RAC4_PAL_CATEGORY_RECORD_H
#define RAC4_PAL_CATEGORY_RECORD_H
#include "common.h"

typedef struct {
    u8 prefix[0x38];
    s32 selection;
    u8 tail[0x28];
} PalCategoryRecord;

typedef struct {
    s32 type;
    s32 selection;
    s32 value;
    s32 f0C;
    s32 f10;
    s32 description;
} PalCategoryRequest;

typedef struct {
    s16 f0;
    s16 text_id;
    s16 title_id;
    s16 f6;
    s16 text;
} PalCategoryResource;

typedef struct {
    u8 prefix[8];
    s16 text_id;
    s16 title_id;
    u8 pad0C[0x2A];
    u16 text;
} PalCategoryDescriptor;

extern PalCategoryRecord D_0030EAA0[];
void func_00498C98(void *);
void *func_0047D250(u32);
void *func_00548D28(s32, s32);

#endif
