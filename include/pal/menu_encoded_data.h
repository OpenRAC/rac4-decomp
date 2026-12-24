#ifndef PAL_MENU_ENCODED_DATA_H
#define PAL_MENU_ENCODED_DATA_H

#include "common.h"

typedef struct {
    u32 length;
    s32 tag;
    u8 *data;
} PalMenuEncodedData;

typedef struct {
    const u8 *bytes;
    u32 length;
} MenuRecordPayload;

s32 func_0040D948(u32 *size, s32 *tag, s32 *tagEnd, MenuRecordPayload *payload, const u8 *record, u32 remaining);
s32 func_0040D948__pal(u32 *size, s32 *tag, s32 *tagEnd, MenuRecordPayload *payload, const u8 *record, u32 remaining);
s32 func_0040AF58__pal(s32 *moved, u8 *a, u32 n, u8 *b, u32 m);

void func_L00_005367F8(PalMenuEncodedData *object);

#endif
