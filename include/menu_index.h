#ifndef RAC4_MENU_INDEX_H
#define RAC4_MENU_INDEX_H

#include "pal/l00_hash_table.h"

typedef struct {
    s32 f0;
    s32 value;
    s32 active;
    u8 pad0C[0xC];
} MenuIndexEntry;

typedef struct {
    s32 f0;
    MenuIndexEntry *entry;
} MenuIndexResult;

typedef struct {
    s32 kind;
    void *payload;
    u8 pad08[8];
    u8 payloadData[8];
    u32 index;
    u8 pad1C[0x14];
} MenuIndexQuery;

extern MenuIndexEntry D_004A0640[];
extern void *D_004A1888[];
extern s32 func_L00_004F8BE0(HashTable *table, s32 key);

#endif
