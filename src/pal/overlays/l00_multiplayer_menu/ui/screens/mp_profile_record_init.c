#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct MpProfileRecord {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 pad06[2];
    s32 f08;
    u8 f0C;
    u8 f0D;
    u8 pad0E[2];
    s32 f10;
    u8 f14;
    u8 f15;
    u8 pad16[2];
    s32 f18;
    u8 f1C;
    u8 f1D;
    u8 pad1E[0x2D - 0x1E];
    u8 f2D;
    u8 pad2E[0x40 - 0x2E];
    u8 f40;
    u8 pad41[0x161 - 0x41];
    u8 f161;
    s16 f162;
    u8 pad164[0x1E0 - 0x164];
} MpProfileRecord;

extern u8 mp_profile_empty_text_l00[];
extern void *libc_memset(void *, s32, u32);

/* Initialize the menu record and its three counters. */
void mp_profile_record_init(MpProfileRecord *obj) {
    libc_memset(obj, 0, 0x1E0);
    obj->f1D = mp_profile_empty_text_l00[0];
    obj->f2D = mp_profile_empty_text_l00[0];
    obj->f40 = 1;
    obj->f04 = 1;
    obj->f05 = 1;
    obj->f08 = 0x32;
    obj->f0C = 1;
    obj->f0D = 1;
    obj->f10 = 0x32;
    obj->f14 = 1;
    obj->f15 = 1;
    obj->f161 = 1;
    obj->f18 = 0x32;
    obj->f162 = 0x300;
    obj->f1C = 1;
}
