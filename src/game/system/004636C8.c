/* cflags: -G16 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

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

typedef struct {
    u8 pad0[0xAC];
    s32 end;
} Heap;

extern Disc D_001C2040;
extern u32 D_001D229C[];
extern u8 D_0023AB00[];

typedef struct {
    s32 step;
    s32 index;
    s32 end;
    s32 data;
} Loading;

extern Loading D_0021DA20;
extern s32 D_0021DAA0;
extern s32 D_0021DAA4;
extern s32 D_0021DD64;
extern struct {
    s32 kind;
} D_0021DD68;
extern s32 D_0021DD6C;
extern s32 D_0021DD84;
extern s32 current_level;
extern s32 D_0021DE7C;

extern s32 func_00157F98(void);
extern void func_001634A8(s32);
extern s32 disc_read_is_busy(void);
extern void func_001638E8(void);
extern s32 func_00163840(s32, s32, s32, s32, s32, s32, s32);
extern void fill_words(s32, s32, s32);
extern void challenge_progress_refresh(void);
extern s32 challenge_pick_next(void);
extern s32 func_00461430(void);
extern void func_004E0820(void);
extern void func_00488E18(void);

/* Whether a level is one of the online levels. */
static inline u8 is_online_level(s32 level) {
    s32 online = 0;

    if (level == 0 || level >= 40) {
        online = 1;
    }
    return online;
}

/* Runs one step of the loading sequence that reads the level's file index and data; returns 1 when it is finished. */
s32 func_004636C8(void) {
    s32 i;
    s32 largest;
    s32 size;

    func_00157F98();
    func_001634A8(0);
    if (disc_read_is_busy() != 0) {
        D_0021DAA0++;
        if (D_0021DD84 == 1 && D_0021DAA0 > 0x2D0) {
            D_0021DAA4 = D_0021DD84;
            D_0021DD84 = 0;
            if (D_0021DA20.step < 3)
                D_0021DA20.step--;
            func_001638E8();
        }
        return 0;
    }
    switch (D_0021DA20.step) {
    case 0:
        largest = 0;
        D_0021DD64 = 0;
        D_0021DD68.kind = 0;
        for (i = 0; i < 128; i++) {
            s32 bytes = D_001C2040.entries[i].size << 11;

            if (largest < bytes) {
                largest = bytes;
            }
        }
        D_0021DA20.end = ((Heap *)D_0023AB00)->end - 0x100;
        fill_words(D_0021DA20.end, 0, 0x100);
        size = (largest + 0xFF) & ~0xFF;
        D_0021DA20.data = D_0021DA20.end - size;
        fill_words(D_0021DA20.data, 0, size);
        size = ((D_001C2040.index_size << 11) + 0xFFF) & ~0xFFF;
        D_0021DA20.index = D_0021DA20.data - size;
        func_001634A8(1);
        func_00163840(0, D_0021DA20.index, D_001C2040.index_sector + D_001C2040.base, D_001C2040.index_size, 0, 0, 0);
        D_0021DA20.step++;
        break;
    case 1:
        if (!is_online_level(current_level)) {
            u8 *block;

            challenge_progress_refresh();
            D_0021DD6C = challenge_pick_next();
            if (D_0021DD6C == -1)
                D_0021DD6C = D_0021DE7C;
            D_0021DE7C = -1;
            block = 0;
            D_0021DD64 = -1;
            D_0021DD68.kind = 0;
            if (func_00461430() == 0) {
                block = (u8 *)(D_0021DA20.index + *(s32 *)D_0021DA20.index);
                D_0021DD64 = *(s32 *)(block + 0x800);
            }
            if (block != 0 && D_0021DD6C != -1) {
                Item *item = (Item *)block + D_0021DD6C;

                D_0021DD68.kind = item->kind;
                D_0021DD64 = item->id;
            }
            if (D_0021DD64 >= 0) {
                func_001634A8(1);
                func_00163840(0, D_0021DA20.data, D_001C2040.entries[D_0021DD64].sector + D_001C2040.base,
                              D_001C2040.entries[D_0021DD64].size, 0, 0, 0);
            }
        }
        D_0021DA20.step++;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        D_0021DA20.step = 8;
        break;
    case 8:
        func_004E0820();
        if (is_online_level(current_level))
            func_00488E18();
        else
            func_00163840(1, D_0021DD64, 0, 0, 0, 0, 0);
        D_0021DA20.step++;
        break;
    case 9:
        if (is_online_level(current_level)) {
            func_00157F98();
            if (D_001D229C[0] != 0xFFFFFFFF)
                D_0021DA20.step++;
        } else {
            D_0021DA20.step++;
        }
        break;
    case 10:
        return 1;
    }
    return 0;
}
