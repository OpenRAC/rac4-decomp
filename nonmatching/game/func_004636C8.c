/* Not matching yet: SIZE ours 968 / disc 1016 (tools/try_func.py func_004636C8 --diff). Not part of the build. */
#include "common.h"

typedef struct {
    s32 sector;
    s32 size;
} Entry;

typedef struct {
    u8 pad0[0xCBB4];
    s32 base;
    u8 padCBB8[0xCBC8 - 0xCBB8];
    s32 index_sector;
    s32 index_size;
    u8 padCBD0[0xD010 - 0xCBD0];
    Entry entries[128];
} Disc;

typedef struct {
    s32 id;
    u8 pad4[0x14];
    u8 kind;
    u8 pad19[7];
} Item;

extern Disc D_001C2040;
extern s32 D_001D229C[];
extern u8 D_0023AB00[];

extern s32 D_0021DA20;
extern s32 D_0021DA24;
extern s32 D_0021DA28;
extern s32 D_0021DA2C;
extern s32 D_0021DAA0;
extern s32 D_0021DAA4;
extern s32 D_0021DD64;
extern s32 D_0021DD68;
extern s32 D_0021DD6C;
extern s32 D_0021DD84;
extern s32 D_0021DE10;
extern s32 D_0021DE7C;

extern void func_00157F98(void);
extern void func_001634A8(s32);
extern s32 func_00163928(void);
extern void func_001638E8(void);
extern void func_00163840(s32, s32, s32, s32, s32, s32, s32);
extern void func_00453608(s32, s32, s32);
extern void func_0046A360(void);
extern s32 func_0046AC80(void);
extern s32 func_00461430(void);
extern void func_004E0820(void);
extern void func_00488E18(void);

static __inline__ s32 done_004636C8(void)
{
    return D_0021DE10 == 0 || D_0021DE10 >= 40;
}

/* Runs one step of the loading sequence that reads the level's file index and data; returns 1 when it is finished. */
s32 func_004636C8(void)
{
    s32 i;
    s32 largest;
    s32 size;

    func_00157F98();
    func_001634A8(0);
    if (func_00163928() != 0) {
        D_0021DAA0++;
        if (D_0021DD84 == 1 && D_0021DAA0 > 0x2D0) {
            D_0021DAA4 = D_0021DD84;
            D_0021DD84 = 0;
            if (D_0021DA20 < 3)
                D_0021DA20--;
            func_001638E8();
        }
        return 0;
    }
    switch (D_0021DA20) {
    case 0:
        largest = 0;
        D_0021DD64 = 0;
        D_0021DD68 = 0;
        for (i = 0; i < 128; i++) {
            size = D_001C2040.entries[i].size << 11;
            if (largest < size)
                largest = size;
        }
        D_0021DA28 = *(s32 *)(D_0023AB00 + 0xAC) - 0x100;
        func_00453608(D_0021DA28, 0, 0x100);
        largest = (largest + 0xFF) & ~0xFF;
        D_0021DA2C = D_0021DA28 - largest;
        func_00453608(D_0021DA2C, 0, largest);
        D_0021DA24 = D_0021DA2C - (((D_001C2040.index_size << 11) + 0xFFF) & ~0xFFF);
        func_001634A8(1);
        func_00163840(0, D_0021DA24, D_001C2040.index_sector + D_001C2040.base, D_001C2040.index_size, 0, 0, 0);
        D_0021DA20++;
        break;
    case 1:
        if (!done_004636C8()) {
            u8 *block;

            func_0046A360();
            D_0021DD6C = func_0046AC80();
            if (D_0021DD6C == -1)
                D_0021DD6C = D_0021DE7C;
            D_0021DE7C = -1;
            block = 0;
            D_0021DD64 = -1;
            D_0021DD68 = 0;
            if (func_00461430() == 0) {
                block = (u8 *)(D_0021DA24 + *(s32 *)D_0021DA24);
                D_0021DD64 = *(s32 *)(block + 0x800);
            }
            if (block != 0 && D_0021DD6C != -1) {
                Item *item = (Item *)block + D_0021DD6C;

                D_0021DD68 = item->kind;
                D_0021DD64 = item->id;
            }
            if (D_0021DD64 >= 0) {
                func_001634A8(1);
                func_00163840(0, D_0021DA2C, D_001C2040.entries[D_0021DD64].sector + D_001C2040.base,
                              D_001C2040.entries[D_0021DD64].size, 0, 0, 0);
            }
        }
        D_0021DA20++;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        D_0021DA20 = 8;
        break;
    case 8:
        func_004E0820();
        if (done_004636C8())
            func_00488E18();
        else
            func_00163840(1, D_0021DD64, 0, 0, 0, 0, 0);
        D_0021DA20++;
        break;
    case 9:
        if (done_004636C8()) {
            func_00157F98();
            if (D_001D229C[0] != -1)
                D_0021DA20++;
        } else {
            D_0021DA20++;
        }
        break;
    case 10:
        return 1;
    }
    return 0;
}
