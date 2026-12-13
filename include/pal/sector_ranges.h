#ifndef RAC4_PAL_SECTOR_RANGES_H
#define RAC4_PAL_SECTOR_RANGES_H

#include "common.h"

typedef struct {
    s32 start;
    s32 count;
} PalSectorRange;

typedef struct {
    PalSectorRange first;
    u8 pad08[0x20];
    PalSectorRange second;
    u8 pad30[0x14C - 0x30];
} PalSectorRow;

/* View from 0x8000 into D_001C20C0. Both ranges use the sector base at 0xDABC. */
typedef struct {
    u8 pad00[0x5ABC];
    s32 sectorBase;
    u8 pad5AC0[8];
    PalSectorRow rows[1];
} PalSectorTable;

typedef struct {
    u8 pad00[0x70];
    s32 index;
    u8 pad74[0x30];
    u8 *end;
    u8 padA8[0x10];
    u8 *first;
    u8 *second;
} PalSectorState;

extern PalSectorState D_00237100;
extern u8 D_001C20C0[];
extern u8 D_001CFB78[];

void func_001634A8(s32 repeat);
u32 func_00163808(s32, u32, u32, u32, u32, s32, s32);

static inline void palReadSectorRange(u8 **dest, s32 start, s32 count) {
    func_001634A8(1);
    func_00163808(0, (u32)*dest, start, count, (u32)D_001CFB78, 0, 0);
}

#endif
