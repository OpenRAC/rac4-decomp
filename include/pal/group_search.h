#ifndef RAC4_PAL_GROUP_SEARCH_H
#define RAC4_PAL_GROUP_SEARCH_H

#include "vu0.h"

typedef struct SearchInfo SearchInfo;

typedef struct {
    u8 pad00[0xAC];
    SearchInfo *info;
} SearchObject;

typedef struct {
    u8 pad00[0x2EF0];
    SearchObject *object;
} SearchPlayer;

typedef struct {
    u8 pad00[0x1D0];
    SearchObject *objects[4];
} SearchWorld;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x9C];
    s16 id;
} SearchItem;

typedef struct {
    SearchItem *item;
    u8 count;
    u8 pad05[3];
} SearchEntry;

s32 func_0047D4E8(void);
void func_L01_005A1370(s32 index);
s32 func_0047C378(vu0_q position, s32 index);

#endif
