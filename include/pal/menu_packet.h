#ifndef RAC4_PAL_MENU_PACKET_H
#define RAC4_PAL_MENU_PACKET_H

#include "menu_entry_array.h"
#include "pal/l00_hash_table.h"

typedef struct MenuResources MenuResources;

typedef struct {
    u8 pad00[0x10];
    MenuEntryArray *f10;
    MenuEntryArray *f14;
    void *f18;
    HashTable *f1C;
    u8 pad20[0x58];
    s32 f78;
    u8 pad7C[0x24];
    MenuResources *fA0;
    u8 padA4[0x3C];
    MenuEntryArray *fE0;
    u8 padE4[0x14];
    MenuEntryArray *fF8;
    u8 padFC[0x14];
    MenuEntryArray *f110;
} PalMenuPacketContext;

void func_L00_00507FF0(PalMenuPacketContext *packet, s32 mode);

#endif
