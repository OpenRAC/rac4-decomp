#ifndef RAC4_PAL_MENU_PACKET_H
#define RAC4_PAL_MENU_PACKET_H

#include "pal/l00_hash_table.h"
#include "pal/menu_connection.h"

struct PalMenuPacketContext {
    PalMenuConnectionMethods *methods;
    u8 pad04[4];
    u64 f08;
    MenuEntryArray *f10;
    MenuEntryArray *f14;
    void *f18;
    HashTable *f1C;
    u64 f20;
    void *f28;
    void *f2C;
    s32 f30;
    u8 pad34[4];
    s64 f38;
    void *f40;
    void *f44;
    void *f48;
    u8 f4C[0x2C];
    s32 f78;
    void *f7C;
    void *f80;
    void *f84;
    void *f88;
    void *f8C;
    void *f90;
    void *f94;
    void *f98;
    void *f9C;
    MenuResources *fA0;
    void *fA4;
    s32 fA8;
    void *fAC;
    void *fB0;
    u32 fB4;
    PalMenuPacketData fB8;
    void *fD8;
    void *fDC;
    MenuEntryArray *fE0;
    u8 padE4[0x14];
    MenuEntryArray *fF8;
    u8 padFC[4];
    void *f100;
    void *f104;
    void *f108;
    void *f10C;
    MenuEntryArray *f110;
    s32 f114;
    s32 f118;
};

typedef struct {
    MenuEntryArray *f0;
    u8 pad04[4];
    MenuEntryArray *f8;
} PalMenuPacketRegistry;

void func_L00_00507FF0(PalMenuPacketContext *packet, s32 mode);
void func_L00_005009A8(PalMenuPacketContext *packet);
void func_L00_0051B248(MenuEntryArray *registry, void *owner, MenuEntryArray **entries);

#endif
